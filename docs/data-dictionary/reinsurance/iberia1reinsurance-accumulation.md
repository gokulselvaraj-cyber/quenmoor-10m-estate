# Iberia1Reinsurance Accumulation

The nightly batch picks up open iberia1reinsurance accumulation records and carries them into the bordereau extract.
The iberia1reinsurance accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| status code | code | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Reinsurance team.
