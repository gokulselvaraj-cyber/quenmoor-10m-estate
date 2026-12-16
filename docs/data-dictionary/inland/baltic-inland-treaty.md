# Baltic Inland Treaty

Every change to a baltic inland treaty is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic inland treaty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| peril code | code | 4 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |

Owner: Finance team.
