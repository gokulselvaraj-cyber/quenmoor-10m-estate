# Iberia Fleet Depot

Finance reconciles the iberia fleet depot totals against the ledger at the end of each period.
The iberia fleet depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 16 |
| updated ts | ts | 26 |
| line count | int | 5 |
| quantity | int | 9 |
| status code | code | 3 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Underwriting team.
