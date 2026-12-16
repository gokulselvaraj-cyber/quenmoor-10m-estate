# Emea Offshore Shipment

Every change to a emea offshore shipment is written to the audit table with the user id and a timestamp.
The emea offshore shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| offshore ref | str | 16 |
| currency code | code | 3 |
| status code | code | 3 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Claims team.
