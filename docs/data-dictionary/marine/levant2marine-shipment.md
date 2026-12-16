# Levant2Marine Shipment

Every change to a levant2marine shipment is written to the audit table with the user id and a timestamp.
Every change to a levant2marine shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 10 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |
| effective date | date | 8 |
| currency code | code | 3 |
| expiry date | date | 8 |
| line count | int | 5 |

Owner: Underwriting team.
