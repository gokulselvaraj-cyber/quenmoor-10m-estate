# Iberia Liability Surveyor

The iberia liability surveyor is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia liability surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| liability ref | str | 16 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| status code | code | 3 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| priority | int | 3 |
| currency code | code | 3 |
| treaty ref | str | 12 |

Owner: Underwriting team.
