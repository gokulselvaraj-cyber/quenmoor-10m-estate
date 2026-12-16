# Iberia1Inland Coverage

The iberia1inland coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1inland coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| cargo class | code | 4 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
