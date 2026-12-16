# Iberia1Fleet Exposure

Finance reconciles the iberia1fleet exposure totals against the ledger at the end of each period.
The iberia1fleet exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 16 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |
| country code | code | 2 |
| broker ref | str | 14 |
| updated ts | ts | 26 |

Owner: Operations team.
