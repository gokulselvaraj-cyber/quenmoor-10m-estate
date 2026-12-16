# Iberia1Project Renewal

Every change to a iberia1project renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1project renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 10 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Operations team.
