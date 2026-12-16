# Iberia1Broker Shipment

Every change to a iberia1broker shipment is written to the audit table with the user id and a timestamp.
The iberia1broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| priority | int | 3 |
| peril code | code | 4 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Underwriting team.
