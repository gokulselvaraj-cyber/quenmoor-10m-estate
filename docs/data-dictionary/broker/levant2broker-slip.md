# Levant2Broker Slip

Finance reconciles the levant2broker slip totals against the ledger at the end of each period.
The levant2broker slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |
| tax amount | dec | 13 |

Owner: Operations team.
