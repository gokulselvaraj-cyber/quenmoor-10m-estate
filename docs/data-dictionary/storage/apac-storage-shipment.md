# Apac Storage Shipment

Every change to a apac storage shipment is written to the audit table with the user id and a timestamp.
Every change to a apac storage shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| storage ref | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |

Owner: Operations team.
