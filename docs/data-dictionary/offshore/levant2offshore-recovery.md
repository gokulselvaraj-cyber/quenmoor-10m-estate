# Levant2Offshore Recovery

The levant2offshore recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2offshore recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| container count | int | 5 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Operations team.
