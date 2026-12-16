# Levant Cargo Peril

The nightly batch picks up open levant cargo peril records and carries them into the bordereau extract.
The levant cargo peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| port of loading | str | 5 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Claims team.
