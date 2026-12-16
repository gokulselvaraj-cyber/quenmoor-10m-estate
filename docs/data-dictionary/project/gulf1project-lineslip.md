# Gulf1Project Lineslip

Finance reconciles the gulf1project lineslip totals against the ledger at the end of each period.
Every change to a gulf1project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 10 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Claims team.
