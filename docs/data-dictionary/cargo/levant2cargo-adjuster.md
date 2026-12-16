# Levant2Cargo Adjuster

Finance reconciles the levant2cargo adjuster totals against the ledger at the end of each period.
Every change to a levant2cargo adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 12 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Operations team.
