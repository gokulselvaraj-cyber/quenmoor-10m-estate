# Emea2Project Shipment

The emea2project shipment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2project shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Claims team.
