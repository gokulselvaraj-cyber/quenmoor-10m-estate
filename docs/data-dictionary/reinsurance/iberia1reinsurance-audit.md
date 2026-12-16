# Iberia1Reinsurance Audit

The nightly batch picks up open iberia1reinsurance audit records and carries them into the bordereau extract.
The iberia1reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 16 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
