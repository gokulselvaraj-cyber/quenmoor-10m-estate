# Nordic Fleet Allocation

Underwriting authority limits apply to the nordic fleet allocation; amounts above the limit go to a referral queue.
The nordic fleet allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Operations team.
