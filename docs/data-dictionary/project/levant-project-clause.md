# Levant Project Clause

Underwriting authority limits apply to the levant project clause; amounts above the limit go to a referral queue.
Finance reconciles the levant project clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 10 |
| line count | int | 5 |
| peril code | code | 4 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Finance team.
