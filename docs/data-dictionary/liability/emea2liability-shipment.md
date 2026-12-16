# Emea2Liability Shipment

The emea2liability shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2liability shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Operations team.
