# Nordic1Fleet Bordereau

The nordic1fleet bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1fleet bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| created ts | ts | 26 |

Owner: Claims team.
