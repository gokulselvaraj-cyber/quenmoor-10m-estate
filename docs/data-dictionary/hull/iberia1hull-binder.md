# Iberia1Hull Binder

Finance reconciles the iberia1hull binder totals against the ledger at the end of each period.
Every change to a iberia1hull binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Finance team.
