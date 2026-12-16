# Gulf1Liability Referral

The gulf1liability referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1liability referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| line count | int | 5 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Operations team.
