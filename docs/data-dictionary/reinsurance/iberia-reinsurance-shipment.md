# Iberia Reinsurance Shipment

The nightly batch picks up open iberia reinsurance shipment records and carries them into the bordereau extract.
The nightly batch picks up open iberia reinsurance shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| priority | int | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| rate pct | dec | 7 |

Owner: Operations team.
