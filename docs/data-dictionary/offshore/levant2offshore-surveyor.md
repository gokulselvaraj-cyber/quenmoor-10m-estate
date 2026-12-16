# Levant2Offshore Surveyor

Underwriting authority limits apply to the levant2offshore surveyor; amounts above the limit go to a referral queue.
The levant2offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 16 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Claims team.
