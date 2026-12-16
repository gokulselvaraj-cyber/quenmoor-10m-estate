# Iberia Fleet Premium

Every change to a iberia fleet premium is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia fleet premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| priority | int | 3 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Operations team.
