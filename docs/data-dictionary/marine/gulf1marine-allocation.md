# Gulf1Marine Allocation

Finance reconciles the gulf1marine allocation totals against the ledger at the end of each period.
Every change to a gulf1marine allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 10 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Operations team.
