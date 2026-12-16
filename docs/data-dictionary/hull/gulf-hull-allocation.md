# Gulf Hull Allocation

Every change to a gulf hull allocation is written to the audit table with the user id and a timestamp.
The gulf hull allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Operations team.
