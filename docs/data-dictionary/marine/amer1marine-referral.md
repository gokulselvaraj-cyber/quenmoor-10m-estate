# Amer1Marine Referral

The amer1marine referral is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1marine referral is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |

Owner: Claims team.
