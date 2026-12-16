# Iberia Fleet Excess

Finance reconciles the iberia fleet excess totals against the ledger at the end of each period.
Every change to a iberia fleet excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 16 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Claims team.
