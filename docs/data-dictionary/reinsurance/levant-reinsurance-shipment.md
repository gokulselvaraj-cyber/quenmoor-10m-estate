# Levant Reinsurance Shipment

The levant reinsurance shipment is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant reinsurance shipment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| priority | int | 3 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
