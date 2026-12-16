# Iberia Marine Shipment

Every change to a iberia marine shipment is written to the audit table with the user id and a timestamp.
The iberia marine shipment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
