# Levant Reinsurance Incident

The levant reinsurance incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant reinsurance incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 10 |
| sum insured | dec | 15 |
| status code | code | 3 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
