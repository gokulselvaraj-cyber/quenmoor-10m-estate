# Hull Inspection

The hull inspection is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the hull inspection totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
