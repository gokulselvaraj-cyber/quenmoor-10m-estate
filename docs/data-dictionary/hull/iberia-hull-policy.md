# Iberia Hull Policy

Finance reconciles the iberia hull policy totals against the ledger at the end of each period.
Every change to a iberia hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| remarks | str | 120 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Finance team.
