# Amer1Liability Insured

Finance reconciles the amer1liability insured totals against the ledger at the end of each period.
Every change to a amer1liability insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Finance team.
