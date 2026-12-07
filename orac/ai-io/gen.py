import random
import sys

N = 200_000
L = 10**9
Q = 200_000

T_RATIO = 0.50
SEED = 42

random.seed(SEED)

def gen():
    nt = int(Q * T_RATIO)
    nm = Q - nt

    assert N + nm <= L
    assert nt <= L

    # Unique displacements, including future updates
    ps = random.sample(range(L), N + nm)
    vs = [random.randint(1, L) for _ in range(N)]

    out = [f"{N} {L} {Q}"]

    def get_u(p, v):
        return (p + v - 1) % L + 1

    for p, v in zip(ps, vs):
        out.append(f"{get_u(p, v)} {v}")

    ts = random.sample(range(1, L + 1), nt)

    ops = ["T"] * nt + ["M"] * nm
    random.shuffle(ops)

    ti = 0
    mi = N

    for op in ops:
        if op == "T":
            out.append(f"T {ts[ti]}")
            ti += 1
        else:
            i = random.randrange(N)
            p = ps[mi]
            u = get_u(p, vs[i])

            out.append(f"M {i + 1} {u}")
            mi += 1

    sys.stdout.write("\n".join(out) + "\n")

gen()
