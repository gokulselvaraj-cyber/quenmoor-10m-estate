# Amer Project Cession

The amer project cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer project cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| net amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Claims team.
