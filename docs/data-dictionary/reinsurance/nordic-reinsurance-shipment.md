# Nordic Reinsurance Shipment

The nordic reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic reinsurance shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| net amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
