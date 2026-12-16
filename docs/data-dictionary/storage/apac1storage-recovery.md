# Apac1Storage Recovery

The apac1storage recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1storage recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| status code | code | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| priority | int | 3 |

Owner: Underwriting team.
