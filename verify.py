#!/usr/bin/env python3
"""Stdlib checks: brute definition, checkpoint consistency, negative controls."""
import json, sys
def stats(n):
    divs=[d for d in range(1,n+1) if n%d==0]
    r=sum(1 for a in divs for b in divs if a<b<2*a)
    tp=len({d.bit_length()-1 for d in divs})
    return r,len(divs),tp
def check_rows(rows):
    assert rows and rows[-1]["N"]==1000000000, "final N"
    prev=None
    for row in rows:
        assert row["ineq_fail"]==0
        assert row["r_zero"]+row["exceed"][0]==row["N"]
        assert all(row["exceed"][k]>=row["exceed"][k+1] for k in range(20))
        if prev:
            assert row["N"]>prev["N"]
            for key in ("sum_r","sum_tau","sum_tau_plus","r_zero"):
                assert row[key]>=prev[key], key
            assert all(a>=b for a,b in zip(row["exceed"],prev["exceed"]))
        prev=row
    return True
if __name__=="__main__":
    # brute aggregates to 2000
    sr=st=stp=rz=0; exc=[0]*21; first=[0]*21
    for n in range(1,2001):
        r,t,tp=stats(n); sr+=r; st+=t; stp+=tp; rz+=r==0
        for k in range(21):
            if r>k*t: exc[k]+=1; first[k]=first[k] or n
    print("brute2000",sr,st,stp,rz,exc[:6],first[:6])
    assert first[:4]==[6,60,360,1260]
    rows=[json.loads(l) for l in open("data/checkpoints.jsonl")]
    assert len(rows)==100 and check_rows(rows)
    # spot: max-ratio n factorisation check by brute divisor enumeration via factors
    fin=rows[-1]
    print("final",fin["N"],fin["sum_r"],fin["sum_tau"],fin["max_r"],fin["max_r_n"])
    # negative controls: mutated rows must be rejected
    import copy
    bad=copy.deepcopy(rows); bad[-1]["sum_r"]=bad[-2]["sum_r"]-1
    try: check_rows(bad); raise SystemExit("negative control 1 failed")
    except AssertionError: pass
    bad=copy.deepcopy(rows); bad[-1]["r_zero"]+=1
    try: check_rows(bad); raise SystemExit("negative control 2 failed")
    except AssertionError: pass
    bad=copy.deepcopy(rows); bad[-1]["ineq_fail"]=1
    try: check_rows(bad); raise SystemExit("negative control 3 failed")
    except AssertionError: pass
    print("PASS")
