# Gulf Cargo Route

Underwriting authority limits apply to the gulf cargo route; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf cargo route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| priority | int | 3 |
| contact email | str | 80 |
| quantity | int | 9 |
| insured name | str | 60 |
| currency code | code | 3 |
| deductible amount | dec | 15 |

Owner: Finance team.
