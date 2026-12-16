# Nordic1Inland Limit

Underwriting authority limits apply to the nordic1inland limit; amounts above the limit go to a referral queue.
The nordic1inland limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| country code | code | 2 |
| line count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |

Owner: Claims team.
