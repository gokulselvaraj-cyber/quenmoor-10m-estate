# Levant2Hull Shipment

The levant2hull shipment is created when the broker binds cover and is closed once the final settlement is posted.
The levant2hull shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| line count | int | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Operations team.
