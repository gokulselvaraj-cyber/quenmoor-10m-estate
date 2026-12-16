# Nordic1Hull Coverage

The nordic1hull coverage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1hull coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 16 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| container count | int | 5 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Finance team.
