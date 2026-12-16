# Amer Transit Policy

The amer transit policy is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer transit policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| transit ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| peril code | code | 4 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
