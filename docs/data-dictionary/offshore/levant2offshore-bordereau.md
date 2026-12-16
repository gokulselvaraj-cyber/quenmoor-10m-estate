# Levant2Offshore Bordereau

Underwriting authority limits apply to the levant2offshore bordereau; amounts above the limit go to a referral queue.
The levant2offshore bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Claims team.
