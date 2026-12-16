# Gulf1Cargo Referral

The nightly batch picks up open gulf1cargo referral records and carries them into the bordereau extract.
The gulf1cargo referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 10 |
| container count | int | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Underwriting team.
