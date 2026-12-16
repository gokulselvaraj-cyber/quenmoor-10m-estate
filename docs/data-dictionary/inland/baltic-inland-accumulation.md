# Baltic Inland Accumulation

Every change to a baltic inland accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic inland accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 10 |
| container count | int | 5 |
| peril code | code | 4 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| line count | int | 5 |

Owner: Operations team.
