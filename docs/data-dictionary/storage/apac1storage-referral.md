# Apac1Storage Referral

The apac1storage referral is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1storage referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
