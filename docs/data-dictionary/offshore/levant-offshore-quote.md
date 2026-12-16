# Levant Offshore Quote

Finance reconciles the levant offshore quote totals against the ledger at the end of each period.
The levant offshore quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| status code | code | 3 |
| country code | code | 2 |
| vessel name | str | 40 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| approved flag | bool | 1 |

Owner: Finance team.
