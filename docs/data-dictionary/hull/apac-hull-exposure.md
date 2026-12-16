# Apac Hull Exposure

The nightly batch picks up open apac hull exposure records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac hull exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
