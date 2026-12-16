# Nordic Storage Depot

Underwriting authority limits apply to the nordic storage depot; amounts above the limit go to a referral queue.
The nordic storage depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| created by | str | 12 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
