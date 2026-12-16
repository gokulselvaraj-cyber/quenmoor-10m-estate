# Iberia1Cargo Shipment

The iberia1cargo shipment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1cargo shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
