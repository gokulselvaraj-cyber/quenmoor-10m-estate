# Amer Broker Shipment

Every change to a amer broker shipment is written to the audit table with the user id and a timestamp.
The amer broker shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Underwriting team.
