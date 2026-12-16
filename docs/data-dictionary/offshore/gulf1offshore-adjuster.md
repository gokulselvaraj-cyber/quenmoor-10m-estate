# Gulf1Offshore Adjuster

Underwriting authority limits apply to the gulf1offshore adjuster; amounts above the limit go to a referral queue.
The gulf1offshore adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |

Owner: Operations team.
