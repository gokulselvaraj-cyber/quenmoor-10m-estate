# Inland Currency

Every change to a inland currency is written to the audit table with the user id and a timestamp.
Finance reconciles the inland currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Operations team.
