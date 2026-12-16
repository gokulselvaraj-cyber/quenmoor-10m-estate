# Cargo Surveyor

The nightly batch picks up open cargo surveyor records and carries them into the bordereau extract.
Underwriting authority limits apply to the cargo surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |

Owner: Finance team.
