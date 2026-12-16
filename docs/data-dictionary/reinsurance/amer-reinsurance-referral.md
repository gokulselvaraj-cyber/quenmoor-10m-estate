# Amer Reinsurance Referral

The nightly batch picks up open amer reinsurance referral records and carries them into the bordereau extract.
The nightly batch picks up open amer reinsurance referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Reinsurance team.
