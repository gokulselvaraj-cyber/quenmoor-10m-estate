# Levant Cargo Referral

Finance reconciles the levant cargo referral totals against the ledger at the end of each period.
The nightly batch picks up open levant cargo referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 10 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Finance team.
