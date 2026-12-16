# Nordic1Storage Cession

Underwriting authority limits apply to the nordic1storage cession; amounts above the limit go to a referral queue.
The nordic1storage cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |

Owner: Underwriting team.
