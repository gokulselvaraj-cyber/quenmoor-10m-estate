# Gulf Broker Allocation

Every change to a gulf broker allocation is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf broker allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| broker ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| effective date | date | 8 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Claims team.
