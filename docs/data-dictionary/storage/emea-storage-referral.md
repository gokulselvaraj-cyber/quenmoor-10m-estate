# Emea Storage Referral

The nightly batch picks up open emea storage referral records and carries them into the bordereau extract.
The nightly batch picks up open emea storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |

Owner: Reinsurance team.
