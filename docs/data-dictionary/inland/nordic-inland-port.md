# Nordic Inland Port

Every change to a nordic inland port is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic inland port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| container count | int | 5 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Operations team.
