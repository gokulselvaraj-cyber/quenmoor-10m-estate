# Nordic1Liability Inspection

The nordic1liability inspection is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1liability inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Operations team.
