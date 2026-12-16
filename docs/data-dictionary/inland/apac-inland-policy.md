# Apac Inland Policy

The nightly batch picks up open apac inland policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac inland policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| status code | code | 3 |
| contact email | str | 80 |
| line count | int | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |

Owner: Underwriting team.
