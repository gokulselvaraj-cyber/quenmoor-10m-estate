# Levant2Project Condition

Underwriting authority limits apply to the levant2project condition; amounts above the limit go to a referral queue.
The levant2project condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |

Owner: Operations team.
