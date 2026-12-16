# Levant Liability Condition

Underwriting authority limits apply to the levant liability condition; amounts above the limit go to a referral queue.
The levant liability condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| port of loading | str | 5 |
| line count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
