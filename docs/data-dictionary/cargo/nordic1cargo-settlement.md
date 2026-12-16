# Nordic1Cargo Settlement

The nordic1cargo settlement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1cargo settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| created ts | ts | 26 |
| created by | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.
