# Iberia1Transit Payment

The nightly batch picks up open iberia1transit payment records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1transit payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |

Owner: Finance team.
