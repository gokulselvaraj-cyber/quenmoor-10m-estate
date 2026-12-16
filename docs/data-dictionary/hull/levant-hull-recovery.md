# Levant Hull Recovery

The levant hull recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant hull recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| priority | int | 3 |
| line count | int | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Underwriting team.
