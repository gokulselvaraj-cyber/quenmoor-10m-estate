# Iberia Hull Slip

Finance reconciles the iberia hull slip totals against the ledger at the end of each period.
Every change to a iberia hull slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Reinsurance team.
