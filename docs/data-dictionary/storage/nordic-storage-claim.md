# Nordic Storage Claim

The nordic storage claim is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic storage claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Operations team.
