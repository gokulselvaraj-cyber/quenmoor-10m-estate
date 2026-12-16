# Nordic Offshore Depot

Underwriting authority limits apply to the nordic offshore depot; amounts above the limit go to a referral queue.
The nordic offshore depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| line count | int | 5 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Underwriting team.
