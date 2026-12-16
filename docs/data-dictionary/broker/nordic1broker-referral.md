# Nordic1Broker Referral

The nightly batch picks up open nordic1broker referral records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1broker referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 10 |
| country code | code | 2 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
