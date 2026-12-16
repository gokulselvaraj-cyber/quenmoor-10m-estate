# Amer Fleet Recovery

The amer fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer fleet recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Operations team.
