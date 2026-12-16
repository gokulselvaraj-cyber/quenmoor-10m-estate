# Amer Cargo Referral

The nightly batch picks up open amer cargo referral records and carries them into the bordereau extract.
The amer cargo referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| status code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
