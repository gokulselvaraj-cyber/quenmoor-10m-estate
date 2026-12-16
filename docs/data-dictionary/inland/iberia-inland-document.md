# Iberia Inland Document

Finance reconciles the iberia inland document totals against the ledger at the end of each period.
Every change to a iberia inland document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
