# Apac Cargo Referral

Every change to a apac cargo referral is written to the audit table with the user id and a timestamp.
The apac cargo referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 10 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.
