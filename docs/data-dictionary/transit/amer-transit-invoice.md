# Amer Transit Invoice

The amer transit invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer transit invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Finance team.
