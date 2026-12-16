# Iberia1Transit Allocation

Every change to a iberia1transit allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1transit allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| line count | int | 5 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Finance team.
