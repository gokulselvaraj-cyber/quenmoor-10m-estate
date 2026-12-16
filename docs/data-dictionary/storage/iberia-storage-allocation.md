# Iberia Storage Allocation

Every change to a iberia storage allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia storage allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Operations team.
