# Amer1Inland Cession

The amer1inland cession is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1inland cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| inland ref | str | 12 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Operations team.
