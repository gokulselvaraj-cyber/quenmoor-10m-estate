# Levant2Fleet Recovery

The levant2fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2fleet recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| net amount | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
