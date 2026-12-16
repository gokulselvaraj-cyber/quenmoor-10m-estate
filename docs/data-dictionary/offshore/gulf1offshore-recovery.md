# Gulf1Offshore Recovery

Finance reconciles the gulf1offshore recovery totals against the ledger at the end of each period.
The gulf1offshore recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| currency code | code | 3 |
| expiry date | date | 8 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
