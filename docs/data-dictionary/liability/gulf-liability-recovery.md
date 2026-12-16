# Gulf Liability Recovery

Underwriting authority limits apply to the gulf liability recovery; amounts above the limit go to a referral queue.
The gulf liability recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 10 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Claims team.
