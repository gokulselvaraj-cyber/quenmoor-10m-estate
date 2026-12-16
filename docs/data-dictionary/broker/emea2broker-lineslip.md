# Emea2Broker Lineslip

Finance reconciles the emea2broker lineslip totals against the ledger at the end of each period.
The emea2broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| country code | code | 2 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |

Owner: Finance team.
