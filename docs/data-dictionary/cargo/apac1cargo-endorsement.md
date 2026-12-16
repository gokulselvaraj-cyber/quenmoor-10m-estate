# Apac1Cargo Endorsement

Underwriting authority limits apply to the apac1cargo endorsement; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1cargo endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 16 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| country code | code | 2 |
| created ts | ts | 26 |
| priority | int | 3 |
| settlement date | date | 8 |
| peril code | code | 4 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Reinsurance team.
