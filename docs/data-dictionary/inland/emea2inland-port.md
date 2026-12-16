# Emea2Inland Port

Finance reconciles the emea2inland port totals against the ledger at the end of each period.
Every change to a emea2inland port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| currency code | code | 3 |
| remarks | str | 120 |
| net amount | dec | 15 |

Owner: Operations team.
