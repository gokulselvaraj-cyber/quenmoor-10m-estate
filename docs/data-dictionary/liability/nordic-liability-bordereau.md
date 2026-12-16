# Nordic Liability Bordereau

The nordic liability bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic liability bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 10 |
| priority | int | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Finance team.
