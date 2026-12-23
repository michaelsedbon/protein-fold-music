import os, json, pickle, time, collections, base64, re, numpy as np, pandas as pd
import scipy.cluster.hierarchy as sch, scipy.spatial.distance as ssd
from scipy.stats import fisher_exact
from sklearn.manifold import TSNE, trustworthiness
C = "/root/claude-science-work/claude-042486f3/.cache/atlas"; t0 = time.time()
pd.set_option("display.width", 250); pd.set_option("display.max_columns", 30)
big = pickle.load(open(os.path.join(C, "big_raw.pkl"), "rb")); _old = {b["acc"] for b in big}; dense = pickle.load(open(os.path.join(C, "dense_raw.pkl"), "rb")); FOLD = {d["acc"]: d["foldname"] for d in dense}; big += [d for d in dense if d["acc"] not in _old]; ids = json.load(open(os.path.join(C, "dense", "all_ids.json"))); OLDIDS = json.load(open(os.path.join(C, "big_ids.json"))); N = len(ids); ix = {a: i for i, a in enumerate(ids)}
cur_lib = {d["id"]: d for d in (json.loads(l.rstrip(",\n")) for l in open("/home/claude/protein-fold-music/structures.json") if l.startswith("{"))}
bigd = {b["acc"]: b for b in big}; E = []
for a in ids:
    if a in bigd: b = bigd[a]; E.append(dict(id=a, name=b["name"], org=b["org"], lin=b["lineage"], pfam=b["pfam"], seq=b["seq"], ca=b["ca"], cb=b["cb"], plddt=b["plddt"], cur=a if a in cur_lib else None, fold=FOLD.get(a)))
    else:
        d = cur_lib[a]; n = len(d["seq"]); E.append(dict(id=a, name=d["name"], org=d["org"], lin="Curated set", pfam=[], seq=d["seq"], ca=np.array(d["ca"], np.float32).reshape(n, 3) / 10, cb=np.array(d["cb"], np.float32).reshape(n, 3) / 10, plddt=np.array(d["plddt"], np.float32), cur=a))
samp = np.array([e["lin"] != "Curated set" for e in E]); lin = np.array([e["lin"] for e in E]); S = [i for i in range(N) if samp[i]]
print(N, "structures;", int(samp.sum()), "sampled;", dict(collections.Counter(lin[samp])), flush=True)

# ---- similarity: TM-align mode on each structure's top candidates, fast-mode value as a fallback
import glob
NM = ["q", "t", "qtm", "ttm", "alntm", "fident"]; t = pd.concat([pd.read_csv(f, sep="\t", header=None, names=NM) for f in [os.path.join(C, "big_tm.m8")] + sorted(glob.glob(os.path.join(C, "dense", "q*.m8")))], ignore_index=True)
for c_ in ("q", "t"): t[c_] = t[c_].astype(str).str.replace(r"\.pdb$", "", regex=True)
t = t[t.q.isin(ix) & t.t.isin(ix)]; print(len(t), "aligned pairs read", flush=True)
A = np.full((N, N), np.nan, np.float32); qi = t.q.map(ix).values; ti = t.t.map(ix).values
np.fmax.at(A, (qi, ti), t.qtm.values.astype(np.float32)); np.fmax.at(A, (ti, qi), t.ttm.values.astype(np.float32)); np.fill_diagonal(A, 1)
off = ~np.eye(N, dtype=bool); cov = (~np.isnan(A[off])).mean()
ref = pd.read_csv(os.path.join(C, "all_tm.m8"), sep="\t", header=None, names=["q", "t", "qtm", "ttm", "alntm", "fident", "alnlen"]); ref = ref[ref.q.isin(ix) & ref.t.isin(ix) & (ref.q != ref.t)]
got = A[ref.q.map(ix).values, ref.t.map(ix).values]; rv = ref.qtm.values; has = ~np.isnan(got)
chk = dict(n=len(rv), n05=int((rv >= 0.5).sum()), found05=int(((rv >= 0.5) & has).sum()), n06=int((rv >= 0.6).sum()), found06=int(((rv >= 0.6) & has).sum()), r=float(np.corrcoef(rv[has], got[has])[0, 1]), mad=float(np.abs(rv[has] - got[has]).mean()))
print(f"pairs aligned in TM-align mode: {cov:.1%} of all. Check on the 663-structure set that was aligned exhaustively: of {chk['n05']} pairs at TM >= 0.5, {chk['found05']} were aligned here ({chk['found05']/chk['n05']:.0%}); of {chk['n06']} at >= 0.6, {chk['found06']} ({chk['found06']/chk['n06']:.0%}); where both exist r = {chk['r']:.3f}, mean abs diff {chk['mad']:.3f}", flush=True)
_af = np.load(os.path.join(C, "big_A_fast.npy")); Af = np.full((N, N), np.nan, np.float32); _oi = np.array([ix[a] for a in OLDIDS]); Af[np.ix_(_oi, _oi)] = _af; del _af; FLOOR = 0.14
A = np.where(np.isnan(A), np.where(np.isnan(Af), FLOOR, np.minimum(Af, 0.45)), A); del Af
Smin = np.minimum(A, A.T); Sav = (A + A.T) / 2

# ---- structure classes and composition
def secondary(ca):
    n = len(ca); D = np.linalg.norm(ca[:, None] - ca[None], axis=-1); ss = np.array(["C"] * n); hx = np.zeros(n, bool)
    i = np.arange(n - 4); hx[:n - 4] = (D[i, i + 2] < 5.9) & (D[i, i + 3] < 5.8) & (D[i, i + 4] < 6.8)
    for k in range(n - 4):
        if hx[k] and (hx[k + 1] or (k > 0 and hx[k - 1])): ss[k:k + 5] = "H"
    Eb = np.zeros(n, bool); ok = lambda a, b, c=5.9: 0 <= a < n and 0 <= b < n and D[a, b] < c
    for k in range(1, n - 1):
        if D[k - 1, k + 1] < 5.9: continue
        for j in np.nonzero(D[k] <= 5.6)[0]:
            if abs(k - j) < 3: continue
            if (ok(k - 1, j + 1) and ok(k + 1, j - 1)) or (ok(k - 1, j - 1) and ok(k + 1, j + 1)) or (ok(k - 1, j + 1) and ok(k + 1, j - 1, 6.6)): Eb[k - 1:k + 2] = True; break
    ss[Eb & (ss != "H")] = "E"; return ss
AAS = "ACDEFGHIKLMNPQRSTVWY"; A3 = dict(A="Ala", R="Arg", N="Asn", D="Asp", C="Cys", Q="Gln", E="Glu", G="Gly", H="His", I="Ile", L="Leu", K="Lys", M="Met", F="Phe", P="Pro", S="Ser", T="Thr", W="Trp", Y="Tyr", V="Val")
for e in E:
    ss = secondary(e["ca"].astype(np.float64)); n = len(ss); e["n"] = n; fh = e["fh"] = float((ss == "H").mean()); fe = e["fe"] = float((ss == "E").mean()); e["pm"] = float(e["plddt"].mean())
    e["ssc"] = "Little regular structure" if fh + fe < 0.25 else "Mostly helix" if fh >= 3 * fe else "Mostly sheet" if fe >= 1.5 * fh else "Helix and sheet"
    cnt = np.array([e["seq"].count(a) for a in AAS], float); e["comp"] = cnt / cnt.sum(); e["clr"] = np.log(cnt + 0.5) - np.log(cnt + 0.5).mean()
    e["hy"] = float(sum(e["seq"].count(a) for a in "AILMFVW") / n); e["ch"] = float((e["seq"].count("K") + e["seq"].count("R") - e["seq"].count("D") - e["seq"].count("E")) / n)
print("structure classes done", round(time.time() - t0), "s", flush=True)

# ---- family range across UniProt
pftax = json.load(open(os.path.join(C, "pfam_tax.json"))); TK = ["all", "Bacteria", "Archaea", "Eukaryota", "Plants", "Fungi", "Metazoa", "Insects", "Vertebrates", "Viruses"]; ANIMAL = {"Insects", "Vertebrates", "Other animals"}
def pf_range(pf):
    t_ = pftax.get(pf) or {}; tot = t_.get("all")
    if not tot or tot < 20 or any(t_.get(k) is None for k in TK): return None
    f = {k: t_[k] / tot for k in TK if k != "all"}
    for g in ("Insects", "Vertebrates", "Fungi", "Plants", "Archaea", "Bacteria"):
        if f[g] >= 0.95: return g, tot, 0
    if f["Metazoa"] >= 0.95: return "Animals", tot, 1
    if f["Eukaryota"] >= 0.95: return "Eukaryotes", tot, 2
    if f["Bacteria"] + f["Archaea"] >= 0.95: return "Prokaryotes", tot, 2
    return "Widespread", tot, 3
for e in E:
    if e["lin"] == "Curated set": e["rg"] = "Unassigned"; e["own"] = False; e["fam"] = "Hand-picked protein; its family range was not looked up."; continue
    best = None
    for pf in e["pfam"]:
        r = pf_range(pf)
        if r and (best is None or r[2] < best[1][2]): best = (pf, r)
    if best is None: e["rg"] = "Unassigned"; e["own"] = False; e["fam"] = "No Pfam family assigned" if not e["pfam"] else ("Family range not looked up: " if any(p_ not in pftax for p_ in e["pfam"]) else "Family too small to judge: ") + ", ".join(e["pfam"]); continue
    pf, (g, tot, _) = best; t_ = pftax[pf]; L = e["lin"]
    if g in ("Insects", "Vertebrates") and L in ANIMAL and g != L: g = "Animals"
    elif g in ("Bacteria", "Archaea") and L in ("Bacteria", "Archaea") and g != L: g = "Prokaryotes"
    elif g not in ("Widespread", "Eukaryotes", "Prokaryotes", "Animals") and g != L: g = "Widespread"
    elif g == "Animals" and L not in ANIMAL: g = "Eukaryotes" if L in ("Plants", "Fungi") else "Widespread"
    if (g == "Eukaryotes" and L in ("Bacteria", "Archaea")) or (g == "Prokaryotes" and L not in ("Bacteria", "Archaea")): g = "Widespread"
    e["rg"] = g; e["own"] = g == L or (g == "Animals" and L in ANIMAL)
    if g == "Widespread": e["fam"] = f"{pf}: found across life. Of {tot:,} UniProt sequences, {t_['Bacteria']/tot:.0%} are bacterial, {t_['Archaea']/tot:.0%} archaeal, {t_['Eukaryota']/tot:.0%} eukaryotic."
    else:
        fr = {"Animals": t_["Metazoa"], "Eukaryotes": t_["Eukaryota"], "Prokaryotes": t_["Bacteria"] + t_["Archaea"]}.get(g, t_.get(g, 0)) / tot
        e["fam"] = f"{pf}: {fr:.1%} of {tot:,} UniProt sequences are from {g.lower()}."

# ---- shape groups
Z = sch.linkage(ssd.squareform(1 - Smin, checks=False), "average"); cl = sch.fcluster(Z, 0.5, "distance"); sizes = collections.Counter(cl)
order = {c: k for k, (c, _) in enumerate(sorted(sizes.items(), key=lambda x: -x[1]))}
unit = [(e["pfam"][0] if e["pfam"] else e["id"], e["lin"]) for e in E]     # one unit = one family in one lineage
print("shape groups at TM >= 0.5:", len(sizes), "; single proteins:", sum(v == 1 for v in sizes.values()), "; 2+:", sum(v >= 2 for v in sizes.values()), "; 10+:", sum(v >= 10 for v in sizes.values()), flush=True)
LINS = ["Bacteria", "Archaea", "Plants", "Fungi", "Insects", "Vertebrates", "Other animals"]
allu = {u for i, u in enumerate(unit) if samp[i]}; nUL = collections.Counter(u[1] for u in allu); nU = len(allu); rows = []
for c in sizes:
    mem = [i for i in np.nonzero(cl == c)[0] if samp[i]]; us = {unit[i] for i in mem}; fams_ = {u[0] for u in us}
    if len(fams_) < 3: continue
    cnt = collections.Counter(u[1] for u in us); L, k = cnt.most_common(1)[0]; p = fisher_exact([[k, len(us) - k], [nUL[L] - k, nU - nUL[L] - (len(us) - k)]], alternative="greater")[1]
    an = sum(v for kk, v in cnt.items() if kk in ANIMAL)
    rows.append(dict(group=order[c], proteins=len(mem), families=len(fams_), units=len(us), top_lineage=L, units_in_top=k, p=p, mix=", ".join(f"{v} {kk}" for kk, v in cnt.most_common()), example=E[mem[0]]["name"], one_lineage=len(cnt) == 1, animals_only=an == len(us), members=mem))
cld = pd.DataFrame(rows).sort_values("p").reset_index(drop=True); m = len(cld); cld["q"] = (cld.p * m / (np.arange(m) + 1))[::-1].cummin()[::-1].clip(upper=1)
sig = cld[cld.q < 0.05]; print(f"{m} shape groups with 3+ families tested (unit = one family in one lineage): {len(sig)} enriched in one lineage at q < 0.05; confined to one lineage: {int(cld.one_lineage.sum())}; animals only: {int(cld.animals_only.sum())}")
print(cld.drop(columns="members").head(25).to_string())

# ---- map, neighbours, best match in other lineages
groups = sorted(sizes); gi = {g: k for k, g in enumerate(groups)}; G = len(groups); memb = [np.nonzero(cl == g)[0] for g in groups]
onehot = np.zeros((N, G), np.float32); onehot[np.arange(N), [gi[c] for c in cl]] = 1; cntg = onehot.sum(0)
GS = (onehot.T @ (Sav @ onehot)) / np.outer(cntg, cntg); np.fill_diagonal(GS, 1); GD = np.clip(1 - (GS + GS.T) / 2, 0, 1)
Y = TSNE(n_components=3, metric="precomputed", init="random", perplexity=25, random_state=0, learning_rate="auto").fit_transform(GD); Y = Y - np.median(Y, 0); Y = Y / np.percentile(np.abs(Y), 98) * 80
tw = float(trustworthiness(GD, Y, n_neighbors=10, metric="precomputed")); X = np.zeros((N, 3))
for k, mm in enumerate(memb):      # inside an island: classical scaling of the members' distances, for display only
    if len(mm) == 1: X[mm[0]] = Y[k]; continue
    D2 = (1 - Sav[np.ix_(mm, mm)]) ** 2; J = np.eye(len(mm)) - 1 / len(mm); w_, v_ = np.linalg.eigh(-J @ D2 @ J / 2); o_ = np.argsort(-w_)[:3]; off = v_[:, o_] * np.sqrt(np.clip(w_[o_], 0, None))
    if off.shape[1] < 3: off = np.pad(off, ((0, 0), (0, 3 - off.shape[1])))
    r_ = np.linalg.norm(off, axis=1).max() or 1; X[mm] = Y[k] + off / r_ * 1.6 * len(mm) ** (1 / 3)
print("island layout: group-level trustworthiness (10 neighbours):", round(tw, 3), round(time.time() - t0), "s", flush=True)
for i, e in enumerate(E):
    e["x"], e["y"], e["z"] = [round(float(v), 2) for v in X[i]]; e["cl"] = order[cl[i]] if sizes[cl[i]] >= 2 else -1; e["cs"] = sizes[cl[i]]
    o = [int(j) for j in np.argsort(-Sav[i])[:8] if j != i][:6]; e["nb"] = [[j, round(float(Sav[i, j]), 2)] for k, j in enumerate(o) if Sav[i, j] >= 0.4 or k < 3]
    mem = np.nonzero(cl == cl[i])[0]; cnt = collections.Counter(lin[mem]); e["cm"] = (f"Group of {len(mem)} look-alike shapes: " + ", ".join(f"{v} {k}" for k, v in cnt.most_common())) if len(mem) >= 2 else ""
    if not samp[i]: e["xm"] = float("nan"); e["xn"] = -1; continue
    grp = ANIMAL if e["rg"] == "Animals" else {e["lin"]}; row = np.where(samp & ~np.isin(lin, list(grp)), A[i], -1); j = int(row.argmax()); e["xm"] = float(row[j]); e["xn"] = j
sh = pd.DataFrame({L: {"proteins": int((lin == L).sum()), "families": len({u[0] for i, u in enumerate(unit) if lin[i] == L}), "look-alike in another lineage (TM>=0.5)": float(np.mean([e["xm"] >= 0.5 for e in E if e["lin"] == L])),
     "family confined to own lineage": int(sum(e["own"] for e in E if e["lin"] == L)), "confined and no look-alike elsewhere": int(sum(e["own"] and e["xm"] < 0.5 for e in E if e["lin"] == L))} for L in LINS}).T
print(sh)

# ---- composition outliers within structure class
for c in sorted({e["ssc"] for e in E}):
    refm = [e for e in E if e["ssc"] == c and e["lin"] != "Curated set"]
    if len(refm) < 10:
        for e in E:
            if e["ssc"] == c: e["oz"] = 0.0; e["cn"] = "Too few proteins in this structure class to judge."
        continue
    cen = np.mean([e["clr"] for e in refm], 0); d = np.array([np.linalg.norm(e["clr"] - cen) for e in refm]); med = np.median(d); mad = 1.4826 * np.median(np.abs(d - med))
    for e in E:
        if e["ssc"] != c: continue
        diff = e["clr"] - cen; e["oz"] = round(float((np.linalg.norm(diff) - med) / mad), 2)
        hi = [AAS[k] for k in np.argsort(-diff)[:3] if diff[k] > 0.9]; lo = [AAS[k] for k in np.argsort(diff)[:3] if diff[k] < -0.9]
        parts = (["rich in " + ", ".join(A3[a] for a in hi)] if hi else []) + (["poor in " + ", ".join(A3[a] for a in lo)] if lo else [])
        e["cn"] = (f"Unusual for a {c.lower()} protein (score {e['oz']:.1f}): " + "; ".join(parts) + ".") if e["oz"] >= 3 and parts else f"Typical for a {c.lower()} protein (score {e['oz']:.1f})." if e["oz"] < 3 else f"Unusual for a {c.lower()} protein (score {e['oz']:.1f})."
oz = np.array([e["oz"] for e in E]); n_out = int(((oz >= 3) & samp).sum()); print("composition outliers (score >= 3):", n_out, "of", int(samp.sum()), dict(collections.Counter(lin[(oz >= 3) & samp])))
comp = pd.DataFrame([e["comp"] for e in E if e["lin"] != "Curated set"], columns=list(AAS)); comp["lin"] = lin[samp]; dev = comp.groupby("lin").mean() * 100 - comp.drop(columns="lin").mean() * 100
for L in LINS: s_ = dev.loc[L].sort_values(); print(f"  {L}: " + ", ".join(f"{a} {v:+.1f}" for a, v in list(s_.items())[-3:][::-1]) + " | " + ", ".join(f"{a} {v:+.1f}" for a, v in list(s_.items())[:3]))
fr = []
for fn_ in sorted(set(FOLD.values())):
    mm = [i for i, e in enumerate(E) if e.get("fold") == fn_]; cc = collections.Counter(cl[mm]); top, k_ = cc.most_common(1)[0]; lc = collections.Counter(lin[mm])
    fr.append(dict(fold=fn_, proteins=len(mm), shape_groups=len(cc), largest_group_share=round(k_ / len(mm), 2), largest_group_size_in_atlas=int(sizes[top]), lineages=", ".join(f"{v} {kk}" for kk, v in lc.most_common())))
fold_tab = pd.DataFrame(fr).sort_values("largest_group_share", ascending=False); fold_tab.to_csv("dense_folds_summary.csv", index=False); print(fold_tab.drop(columns="lineages").to_string())
print("island sizes: 2-4:", sum(2 <= v <= 4 for v in sizes.values()), "5-9:", sum(5 <= v <= 9 for v in sizes.values()), "10-29:", sum(10 <= v <= 29 for v in sizes.values()), "30+:", sum(v >= 30 for v in sizes.values()), "largest", max(sizes.values()))
pickle.dump(dict(cl=cl, cld=cld, sh=sh, X=X, chk=chk, cov=cov, tw=tw, sizes=sizes, order=order, n_out=n_out, fold_tab=fold_tab), open(os.path.join(C, "dense_analysis.pkl"), "wb")); print("saved", round(time.time() - t0), "s")

# ================= export for the app =================
import shutil
def b64(a): return base64.b64encode(np.ascontiguousarray(a).tobytes()).decode()
fi = pickle.load(open(os.path.join(C, "fam_index.pkl"), "rb")); famidx, famof = fi["famidx"], fi["famof"]
P = []; chunks = collections.defaultdict(dict)
for i, e in enumerate(E):
    d = dict(id=e["id"], name=e["name"], org=e["org"], lin=e["lin"], n=e["n"], pm=round(e["pm"], 1), x=e["x"], y=e["y"], z=e["z"], cl=e["cl"], cm=e["cm"], rg=e["rg"], own=bool(e["own"]),
             xm=(round(e["xm"], 3) if e["xm"] == e["xm"] else 0), xn=e["xn"], fam=e["fam"], ssc=e["ssc"], oz=e["oz"], cn=e["cn"], hy=round(e["hy"], 3), ch=round(e["ch"], 3), nb=e["nb"])
    if e["cur"]: d["cur"] = e["cur"]
    if e.get("fold"): d["fd"] = e["fold"]
    if e["lin"] != "Curated set": chunks[e["lin"]][e["id"]] = [e["seq"], b64(np.clip(np.rint(e["plddt"]), 0, 100).astype(np.uint8)), b64(np.rint(e["ca"] * 10).astype("<i2")), b64(np.rint(e["cb"] * 10).astype("<i2"))]
    P.append(d)
novel = sorted([i for i in S if E[i]["own"] and E[i]["xm"] < 0.5], key=lambda i: E[i]["xm"]); shared = sorted([i for i in S if E[i]["own"] and E[i]["xm"] >= 0.5], key=lambda i: -E[i]["xm"]); outl = sorted(S, key=lambda i: -E[i]["oz"])[:20]
n_own = sum(E[i]["own"] for i in S); n_org = len({E[i]["org"] for i in S}); n_fam = len({u[0] for i, u in enumerate(unit) if samp[i]})
conf = cld[cld.one_lineage | cld.animals_only].sort_values("families", ascending=False); span = cld.assign(nl=cld.mix.str.count(",") + 1).sort_values(["nl", "families"], ascending=False)
find = [
 dict(title="Shape groups found in one branch only", text=f"Groups of look-alike shapes built by at least three different families, all from one lineage or all from animals. {len(conf)} of the {m} groups tested qualify; {len(sig)} are statistically enriched in one lineage after correction.", rows=[[int(r.members[0]), (("animals" if r.animals_only and not r.one_lineage else r.top_lineage) + f", {r.families} families")] for r in conf.head(18).itertuples()]),
 dict(title="Confined families with no look-alike elsewhere", text=f"{len(novel)} of the {len(S):,} sampled proteins belong to a family that UniProt finds almost only in their own lineage, with no similar shape (TM 0.5 or more) among the proteins sampled from other lineages. Lowest scores first.", rows=[[i, f"best TM {E[i]['xm']:.2f}"] for i in novel[:30]]),
 dict(title="Strongest composition outliers", text=f"Amino-acid make-up compared with other proteins of the same helix and sheet class. {n_out} of {len(S):,} score 3 or more.", rows=[[i, f"score {E[i]['oz']:.1f}"] for i in outl]),
 dict(title="Shapes shared across the most lineages", text="Groups of look-alike shapes whose families come from many lineages: the old, universal folds.", rows=[[int(r.members[0]), f"{r.families} families, {r.nl} lineages"] for r in span.head(14).itertuples()]),
]
cnts = collections.Counter(lin[samp])
meta = dict(n=len(S), lead=f"A 3D map of protein shapes: {len(S):,} AlphaFold models from seven lineages, plus the hand-picked proteins. Each island is a group of proteins with the same fold; lone points have no look-alike in the atlas. The axes have no meaning. Drag to rotate, scroll to zoom, click a point to load and play that protein.",
 notes=[
  f"Sample: {len(S):,} reviewed UniProt proteins of 80 to 400 residues from {n_org} species and {n_fam:,} families, in two parts: a broad sample with up to three members of a family per lineage, and a dense sample of 44 common folds (CATH topologies) with up to 95 members each. Per lineage: " + ", ".join(f"{L} {cnts[L]}" for L in LINS) + ". Only confident AlphaFold models were kept (mean pLDDT 70 or more), which removes far more eukaryote than bacterial or archaeal proteins.",
  f"Shape similarity: each structure was aligned with Foldseek in TM-align mode against its 200 best candidates, {cov:.1%} of all pairs. On the 663 structures that were earlier aligned against everything, this shortlist contains {chk['found05']/chk['n05']:.0%} of the pairs scoring 0.5 or more and {chk['found06']/chk['n06']:.0%} of those scoring 0.6 or more, so some weak look-alikes are missed.",
  f"Shape groups: average-linkage clustering at TM 0.5 gives {len(sizes):,} groups, {sum(v == 1 for v in sizes.values()):,} of them a single protein.",
  f"Lineage tests count each family once per lineage, so three relatives from one lineage are not treated as three independent finds. Of {m} groups built by three or more families, {len(sig)} are enriched in one lineage (Fisher exact test, corrected for multiple testing, q below 0.05).",
  f"Family range: for each Pfam family, all UniProt sequences were counted by lineage; a family is confined when 95% or more fall in one lineage. {n_own} of {len(S):,} sampled proteins qualify. UniProt is dominated by bacterial sequences and unevenly sampled.",
  f"Map layout: every group of look-alike shapes is drawn as one island, and proteins with no look-alike as single points. Islands are placed by a t-SNE layout of the average similarity between groups (trustworthiness {tw:.2f} for 10 neighbours), so neighbouring islands tend to be related but distances across the map are not reliable. Positions inside an island are only for display. Family ranges were not looked up for families that entered with the dense sample.",
  "Helix and sheet content is estimated from backbone geometry, the same way as elsewhere in this app. Viruses are absent because AlphaFold DB barely covers them."])
ATLAS = dict(lineages=LINS + ["Curated set"], meta=meta, p=P, find=find, fams=famidx, famOf=famof)
dump = lambda o: json.dumps(o, separators=(",", ":"), ensure_ascii=False, default=lambda v: v.item()).replace("<", "\\u003c")
tot = {}
for base in ("/home/claude/protein-fold-music", "/home/claude/app"):
    open(os.path.join(base, "atlas.js"), "w").write("// Generated by the atlas analysis: map positions and annotations. Coordinates are in atlas/<lineage>.js.\nwindow.ATLAS=" + dump(ATLAS) + ";\n")
    shutil.rmtree(os.path.join(base, "atlas"), ignore_errors=True); os.makedirs(os.path.join(base, "atlas"))
    for L, dd in chunks.items():
        fn = re.sub(r"[^a-z]+", "-", L.lower()) + ".js"; js = "(window.ATLAS_COORDS=window.ATLAS_COORDS||{})[" + json.dumps(L) + "]=" + dump(dd) + ";\n"; open(os.path.join(base, "atlas", fn), "w").write(js); tot[fn] = round(len(js) / 1e6, 2)
print("atlas.js", round(os.path.getsize("/home/claude/app/atlas.js") / 1e6, 2), "MB; coordinate files (MB):", tot)
tab = pd.DataFrame([dict(uniprot=e["id"], name=e["name"], organism=e["org"], lineage=e["lin"], length=e["n"], mean_plddt=round(e["pm"], 1), helix_fraction=round(e["fh"], 3), strand_fraction=round(e["fe"], 3), structure_class=e["ssc"], pfam=";".join(e["pfam"]), family_range=e["rg"],
    family_confined_to_own_lineage=e["own"], best_tm_in_other_lineages=round(e["xm"], 3), best_match_other_lineage=E[e["xn"]]["id"] if e["xn"] >= 0 else "", shape_group=e["cl"], shape_group_size=e["cs"], composition_outlier_score=e["oz"], hydrophobic_fraction=round(e["hy"], 3), net_charge_per_residue=round(e["ch"], 3), family_tree=famof.get(e["id"], ""), map_x=e["x"], map_y=e["y"], map_z=e["z"]) for e in E if e["lin"] != "Curated set"])
tab.to_csv("atlas_proteins.csv", index=False); cld.drop(columns="members").to_csv("shape_groups_lineage_test.csv", index=False); sh.to_csv("lineage_summary.csv")
def md_table(d):
    cols = list(d.columns); out = ["| " + " | ".join(map(str, cols)) + " |", "|" + "---|" * len(cols)]
    for _, r in d.iterrows(): out.append("| " + " | ".join(str(r[c]).replace("|", "\\|") for c in cols) + " |")
    return "\n".join(out)
sh2 = sh.reset_index().rename(columns={"index": "lineage"}); sh2["look-alike in another lineage (TM>=0.5)"] = (sh2["look-alike in another lineage (TM>=0.5)"] * 100).round(0).astype(int).astype(str) + "%"
for c in ("proteins", "families", "family confined to own lineage", "confined and no look-alike elsewhere"): sh2[c] = sh2[c].astype(int)
fmt = lambda d: d.assign(p=d.p.map(lambda v: f"{v:.2g}"), q=d.q.map(lambda v: f"{v:.2g}"))
t_sig = fmt(sig[["proteins", "families", "top_lineage", "units_in_top", "units", "mix", "example", "p", "q"]].head(20)) if len(sig) else None
t_conf = conf[["proteins", "families", "mix", "example"]].head(20)
nov = pd.DataFrame([dict(lineage=E[i]["lin"], protein=E[i]["name"], organism=E[i]["org"], best_TM_elsewhere=round(E[i]["xm"], 2), family=E[i]["fam"]) for i in novel[:25]])
out = pd.DataFrame([dict(lineage=E[i]["lin"], protein=E[i]["name"], organism=E[i]["org"], score=E[i]["oz"], note=E[i]["cn"]) for i in outl[:12]])
ft = pd.read_csv("family_trees_summary.csv") if os.path.exists("family_trees_summary.csv") else None
rep = f"""# Protein shape atlas across seven lineages (broad sample plus 44 densely sampled folds)

## What was done

- **Sample.** {len(S):,} reviewed UniProt proteins, 80 to 400 residues, from {n_org} species and {n_fam:,} Pfam families, in a broad sample (up to three members of a family per lineage) plus a dense sample of 44 common CATH topologies (up to 95 members each, as many lineages as have reviewed entries); per lineage: {", ".join(f"{L} {cnts[L]}" for L in LINS)}. Only confident AlphaFold models were kept (mean pLDDT 70 or more, at most 25% of residues under 50). "Other animals" is smaller because fewer reviewed candidates were available.
- **Shape comparison.** Foldseek 11 in TM-align mode, each structure against its 200 best candidates ({cov:.1%} of all pairs). Pairs outside the shortlist keep a capped fast-mode score, which never reaches the 0.5 threshold.
- **Check of the shortlist.** On the 663 structures aligned exhaustively in the first atlas, the shortlist contains {chk['found05']} of {chk['n05']} pairs at TM 0.5 or more ({chk['found05']/chk['n05']:.0%}) and {chk['found06']} of {chk['n06']} at 0.6 or more ({chk['found06']/chk['n06']:.0%}); where both exist r = {chk['r']:.3f}.
- **Shape groups.** Average-linkage clustering on TM-score normalised by the longer chain, cut at 0.5.
- **Lineage test.** One unit is one family in one lineage. For each shape group built by three or more families: Fisher exact test of its most common lineage against all units, Benjamini-Hochberg correction.
- **Family range, composition, map.** As in the first atlas: UniProt-wide Pfam counts with a 95% threshold; centred log-ratio composition distance within helix and sheet class; island layout (group-level t-SNE, trustworthiness {tw:.2f}). Family ranges were looked up only for families in the broad sample.

## Results

### Are some folds specific to one lineage?

Clustering gives {len(sizes):,} shape groups, {sum(v == 1 for v in sizes.values()):,} of them single proteins. {m} groups are built by three or more families. {len(sig)} of these are enriched in one lineage at q < 0.05, and {len(conf)} contain families from one lineage only, or from animals only.

{"Groups enriched in one lineage (q < 0.05):" + chr(10) + chr(10) + md_table(t_sig) if t_sig is not None else "No group passes q < 0.05."}

Groups whose families all come from one lineage, or all from animals (largest first):

{md_table(t_conf) if len(t_conf) else "None."}

{md_table(sh2)}

The 25 confined-family proteins with the weakest match in other lineages:

{md_table(nov)}

### Do the densely sampled folds form single islands?

{md_table(fold_tab)}

### Composition outliers

{n_out} of {len(S):,} sampled proteins score 3 or more.

{md_table(out)}

### Family trees

{md_table(ft) if ft is not None else ""}

Trees: MAFFT alignment, IQ-TREE 3 with LG+G4, marginal ancestral states at every internal node, midpoint rooting. The oldest ancestor sits on the rooting branch and takes the average of its two neighbours' state probabilities. An ancestor has a residue at a column when at least half of its descendants do. For playback, each ancestor borrows the coordinates of its closest living descendant; "mean_dropped" is the number of inferred residues with no counterpart in that structure.

## Limits

- The shortlist misses some weak look-alikes, so "no look-alike elsewhere" is less strict a claim than in the exhaustive first atlas.
- The confidence filter under-represents disordered and young eukaryote proteins.
- UniProt is bacteria-heavy and unevenly sampled; small families can look confined by chance.
- Pfam families are defined by sequence; shape groups by structure. A "lineage-only shape group" still rests on the proteins sampled.
- Midpoint rooting is approximate, and ancestral sequences are point estimates; confidence per node is in the app.
- Helix and strand content come from a C-alpha geometry rule, not DSSP. Viruses are absent.
"""
open("REPORT.md", "w").write(rep); print(len(rep), "characters in REPORT.md"); print("novel:", len(novel), "shared:", len(shared), "confined groups:", len(conf), "sig:", len(sig))
print(conf.drop(columns="members").head(15).to_string())
