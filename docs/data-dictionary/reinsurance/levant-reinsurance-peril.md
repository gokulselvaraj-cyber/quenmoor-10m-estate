# Levant Reinsurance Peril

Finance reconciles the levant reinsurance peril totals against the ledger at the end of each period.
Every change to a levant reinsurance peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |
| created ts | ts | 26 |
| created by | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |

Owner: Operations team.
