# Baltic Storage Slip

Underwriting authority limits apply to the baltic storage slip; amounts above the limit go to a referral queue.
The baltic storage slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| peril code | code | 4 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
