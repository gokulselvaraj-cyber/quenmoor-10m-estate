# Nordic Hull Currency

Finance reconciles the nordic hull currency totals against the ledger at the end of each period.
Every change to a nordic hull currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| cargo class | code | 4 |

Owner: Operations team.
