# Project Shipment

Every change to a project shipment is written to the audit table with the user id and a timestamp.
Every change to a project shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 16 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Operations team.
