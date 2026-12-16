# Levant Hull Adjuster

The levant hull adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant hull adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |

Owner: Claims team.
