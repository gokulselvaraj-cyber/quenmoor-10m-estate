# Nordic1Liability Settlement

The nordic1liability settlement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| status code | code | 3 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| line count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |

Owner: Underwriting team.
