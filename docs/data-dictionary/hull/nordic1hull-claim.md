# Nordic1Hull Claim

Underwriting authority limits apply to the nordic1hull claim; amounts above the limit go to a referral queue.
The nordic1hull claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Operations team.
