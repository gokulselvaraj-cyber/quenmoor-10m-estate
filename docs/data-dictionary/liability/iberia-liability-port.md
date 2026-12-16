# Iberia Liability Port

Finance reconciles the iberia liability port totals against the ledger at the end of each period.
Every change to a iberia liability port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
