# Hull Audit

The hull audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a hull audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| line count | int | 5 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Finance team.
