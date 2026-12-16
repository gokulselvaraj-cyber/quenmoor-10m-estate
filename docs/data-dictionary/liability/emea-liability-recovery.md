# Emea Liability Recovery

Finance reconciles the emea liability recovery totals against the ledger at the end of each period.
The emea liability recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Finance team.
