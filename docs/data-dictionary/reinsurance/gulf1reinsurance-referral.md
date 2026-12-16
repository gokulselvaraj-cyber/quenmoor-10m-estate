# Gulf1Reinsurance Referral

The nightly batch picks up open gulf1reinsurance referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1reinsurance referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Underwriting team.
