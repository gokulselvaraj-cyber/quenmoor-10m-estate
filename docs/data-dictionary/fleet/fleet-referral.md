# Fleet Referral

Underwriting authority limits apply to the fleet referral; amounts above the limit go to a referral queue.
The fleet referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| broker ref | str | 14 |
| contact email | str | 80 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Finance team.
