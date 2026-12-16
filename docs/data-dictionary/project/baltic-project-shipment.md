# Baltic Project Shipment

Every change to a baltic project shipment is written to the audit table with the user id and a timestamp.
Every change to a baltic project shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| insured name | str | 60 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Operations team.
