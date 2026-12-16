# Iberia Marine Referral

The iberia marine referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia marine referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| contact email | str | 80 |
| cargo class | code | 4 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| line count | int | 5 |

Owner: Reinsurance team.
