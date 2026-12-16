# Iberia Liability Shipment

The iberia liability shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia liability shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| liability ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Finance team.
