# Offshore Settlement

Finance reconciles the offshore settlement totals against the ledger at the end of each period.
The offshore settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| offshore ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| priority | int | 3 |
| created by | str | 12 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| container count | int | 5 |
| settlement date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |

Owner: Claims team.
