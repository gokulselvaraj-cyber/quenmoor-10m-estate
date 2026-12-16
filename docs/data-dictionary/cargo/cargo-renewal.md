# Cargo Renewal

The cargo renewal is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the cargo renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |
| rate pct | dec | 7 |

Owner: Operations team.
