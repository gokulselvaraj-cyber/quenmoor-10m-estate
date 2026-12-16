# Nordic1Project Shipment

The nordic1project shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1project shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| peril code | code | 4 |
| quantity | int | 9 |
| contact email | str | 80 |
| settlement date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Operations team.
