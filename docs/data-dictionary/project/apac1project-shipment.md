# Apac1Project Shipment

Finance reconciles the apac1project shipment totals against the ledger at the end of each period.
The apac1project shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| currency code | code | 3 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Reinsurance team.
