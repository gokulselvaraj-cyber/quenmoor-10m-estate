# Gulf Liability Shipment

The gulf liability shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf liability shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Operations team.
