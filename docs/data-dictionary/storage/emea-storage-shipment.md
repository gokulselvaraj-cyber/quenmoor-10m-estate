# Emea Storage Shipment

The emea storage shipment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea storage shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| effective date | date | 8 |

Owner: Underwriting team.
