# Project Exposure

Underwriting authority limits apply to the project exposure; amounts above the limit go to a referral queue.
The project exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| broker ref | str | 14 |
| status code | code | 3 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |

Owner: Claims team.
