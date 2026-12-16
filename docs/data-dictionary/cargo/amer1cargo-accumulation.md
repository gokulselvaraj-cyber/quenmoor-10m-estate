# Amer1Cargo Accumulation

The amer1cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1cargo accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 10 |
| priority | int | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
