# Iberia Cargo Peril

Finance reconciles the iberia cargo peril totals against the ledger at the end of each period.
The iberia cargo peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Operations team.
