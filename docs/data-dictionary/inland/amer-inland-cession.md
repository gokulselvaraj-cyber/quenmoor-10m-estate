# Amer Inland Cession

Finance reconciles the amer inland cession totals against the ledger at the end of each period.
Every change to a amer inland cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Finance team.
