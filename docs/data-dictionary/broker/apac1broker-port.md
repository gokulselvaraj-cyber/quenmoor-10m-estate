# Apac1Broker Port

Finance reconciles the apac1broker port totals against the ledger at the end of each period.
Every change to a apac1broker port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created by | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| expiry date | date | 8 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Claims team.
