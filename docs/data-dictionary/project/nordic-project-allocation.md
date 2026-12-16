# Nordic Project Allocation

Finance reconciles the nordic project allocation totals against the ledger at the end of each period.
Every change to a nordic project allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 10 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| created by | str | 12 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| deductible amount | dec | 15 |

Owner: Claims team.
