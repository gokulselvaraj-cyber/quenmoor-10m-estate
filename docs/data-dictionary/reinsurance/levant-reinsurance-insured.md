# Levant Reinsurance Insured

The levant reinsurance insured is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant reinsurance insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Underwriting team.
