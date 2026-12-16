# Amer Project Shipment

Every change to a amer project shipment is written to the audit table with the user id and a timestamp.
The amer project shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 10 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Underwriting team.
