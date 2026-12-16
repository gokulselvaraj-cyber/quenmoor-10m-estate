# Nordic1Cargo Quote

Finance reconciles the nordic1cargo quote totals against the ledger at the end of each period.
Every change to a nordic1cargo quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
