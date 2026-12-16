# Iberia Project Shipment

Underwriting authority limits apply to the iberia project shipment; amounts above the limit go to a referral queue.
Every change to a iberia project shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
