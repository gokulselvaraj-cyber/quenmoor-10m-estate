# Iberia1Marine Shipment

Every change to a iberia1marine shipment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1marine shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Claims team.
