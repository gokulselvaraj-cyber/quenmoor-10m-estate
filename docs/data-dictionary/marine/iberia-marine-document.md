# Iberia Marine Document

The iberia marine document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia marine document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
