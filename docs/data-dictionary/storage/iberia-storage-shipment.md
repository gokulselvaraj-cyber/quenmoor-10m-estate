# Iberia Storage Shipment

Every change to a iberia storage shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia storage shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |

Owner: Operations team.
