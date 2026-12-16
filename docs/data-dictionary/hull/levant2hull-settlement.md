# Levant2Hull Settlement

The levant2hull settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant2hull settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| currency code | code | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Claims team.
