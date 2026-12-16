# Iberia Reinsurance Referral

Underwriting authority limits apply to the iberia reinsurance referral; amounts above the limit go to a referral queue.
The iberia reinsurance referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 10 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Claims team.
