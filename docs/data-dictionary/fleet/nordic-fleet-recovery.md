# Nordic Fleet Recovery

Finance reconciles the nordic fleet recovery totals against the ledger at the end of each period.
The nordic fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| created by | str | 12 |
| net amount | dec | 15 |

Owner: Claims team.
