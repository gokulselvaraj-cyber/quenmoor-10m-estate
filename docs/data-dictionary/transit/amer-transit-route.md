# Amer Transit Route

Finance reconciles the amer transit route totals against the ledger at the end of each period.
The amer transit route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| status code | code | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Finance team.
