#include <stdio.h>
#define MAXN 100005
#define MAXM 200005
#define HS 524288
int parent[MAXN], sz[MAXN];
int u[MAXM], v[MAXM];
int removed[MAXM], ans[MAXM];
long long hkey[HS];
int hvalue[HS];

int find(int x)
{
while (parent[x] != x)
{
parent[x] = parent[parent[x]];
x = parent[x];
}
return x;
}
int unite(int a, int b)
{
a = find(a);
b = find(b);

if (a == b)
return 0;

22

if (sz[a] < sz[b])
{
int t = a;
a = b;
b = t;
}

parent[b] = a;
sz[a] += sz[b];

return 1;
}

long long makeKey(int a, int b)
{
if (a > b)
{
int t = a;
a = b;
b = t;
}

return (long long)a * 100001LL + b;
}

unsigned int hashKey(long long key)
{
key ^= key >> 23;
key *= 0x2127599bf4325c37ULL;
key ^= key >> 47;

23

return (unsigned int)key & (HS - 1);
}

void insertEdge(long long key, int index)
{
unsigned int p = hashKey(key);

while (hvalue[p] != 0)
p = (p + 1) & (HS - 1);

hkey[p] = key;
hvalue[p] = index;
}

int getEdge(long long key)
{
unsigned int p = hashKey(key);

while (hvalue[p] != 0)
{
if (hkey[p] == key)
return hvalue[p];

p = (p + 1) & (HS - 1);
}

return 0;
}

24

int main(void)
{
int n, m, k;
int i, a, b, index;
int components;

scanf("%d %d %d", &n, &m, &k);

for (i = 1; i <= n; i++)
{
parent[i] = i;
sz[i] = 1;
}

for (i = 1; i <= m; i++)
{
scanf("%d %d", &u[i], &v[i]);
insertEdge(makeKey(u[i], v[i]), i);
}

for (i = 0; i < k; i++)
{
scanf("%d %d", &a, &b);

index = getEdge(makeKey(a, b));

removed[index] = 1;
ans[i] = index;
}

25

components = n;

for (i = 1; i <= m; i++)
{
if (!removed[i])
components -= unite(u[i], v[i]);
}

for (i = k - 1; i >= 0; i--)
{
index = ans[i];

ans[i] = components;

components -= unite(u[index], v[index]);
}

for (i = 0; i < k; i++)
printf("%d\n", ans[i]);

return 0;
}
