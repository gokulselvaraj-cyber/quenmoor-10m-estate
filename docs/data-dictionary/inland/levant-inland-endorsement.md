# Levant Inland Endorsement

Finance reconciles the levant inland endorsement totals against the ledger at the end of each period.
The nightly batch picks up open levant inland endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 16 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| status code | code | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| quantity | int | 9 |
| broker ref | str | 14 |

Owner: Finance team.
