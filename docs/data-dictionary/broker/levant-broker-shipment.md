# Levant Broker Shipment

The levant broker shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant broker shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| broker ref | str | 16 |
| effective date | date | 8 |
| priority | int | 3 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| container count | int | 5 |
| insured name | str | 60 |
| line count | int | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
