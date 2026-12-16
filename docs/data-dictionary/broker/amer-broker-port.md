# Amer Broker Port

Finance reconciles the amer broker port totals against the ledger at the end of each period.
Every change to a amer broker port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Underwriting team.
