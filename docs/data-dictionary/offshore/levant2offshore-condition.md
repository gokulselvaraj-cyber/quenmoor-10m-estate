# Levant2Offshore Condition

Underwriting authority limits apply to the levant2offshore condition; amounts above the limit go to a referral queue.
The levant2offshore condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| offshore ref | str | 10 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
