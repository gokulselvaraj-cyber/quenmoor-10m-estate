# Levant2Cargo Payment

Underwriting authority limits apply to the levant2cargo payment; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2cargo payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| country code | code | 2 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| priority | int | 3 |
| cargo class | code | 4 |

Owner: Finance team.
