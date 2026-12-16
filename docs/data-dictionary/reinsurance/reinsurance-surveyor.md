# Reinsurance Surveyor

The nightly batch picks up open reinsurance surveyor records and carries them into the bordereau extract.
The reinsurance surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| reinsurance ref | str | 16 |
| port of loading | str | 5 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Underwriting team.
