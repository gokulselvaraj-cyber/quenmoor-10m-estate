# Levant2Offshore Port

Finance reconciles the levant2offshore port totals against the ledger at the end of each period.
Every change to a levant2offshore port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 16 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| cargo class | code | 4 |
| effective date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |

Owner: Finance team.
