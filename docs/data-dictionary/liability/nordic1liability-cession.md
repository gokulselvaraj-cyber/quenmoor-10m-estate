# Nordic1Liability Cession

The nordic1liability cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1liability cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| created by | str | 12 |
| peril code | code | 4 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Reinsurance team.
