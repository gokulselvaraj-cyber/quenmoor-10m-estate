# Emea2Marine Shipment

The nightly batch picks up open emea2marine shipment records and carries them into the bordereau extract.
Every change to a emea2marine shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| insured name | str | 60 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
