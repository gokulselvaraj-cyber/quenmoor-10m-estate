# Apac1Hull Limit

The apac1hull limit is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1hull limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| hull ref | str | 10 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Claims team.
