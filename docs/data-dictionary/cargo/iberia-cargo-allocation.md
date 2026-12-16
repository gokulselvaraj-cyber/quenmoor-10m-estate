# Iberia Cargo Allocation

Finance reconciles the iberia cargo allocation totals against the ledger at the end of each period.
Every change to a iberia cargo allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Claims team.
