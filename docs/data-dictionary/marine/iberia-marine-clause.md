# Iberia Marine Clause

Every change to a iberia marine clause is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia marine clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 16 |
| quantity | int | 9 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Claims team.
