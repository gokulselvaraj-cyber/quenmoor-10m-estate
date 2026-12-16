# Apac1Inland Reserve

Underwriting authority limits apply to the apac1inland reserve; amounts above the limit go to a referral queue.
The apac1inland reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| insured name | str | 60 |
| remarks | str | 120 |

Owner: Operations team.
