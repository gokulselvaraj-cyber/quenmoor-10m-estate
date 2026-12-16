# Amer1Offshore Condition

The amer1offshore condition is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the amer1offshore condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Operations team.
