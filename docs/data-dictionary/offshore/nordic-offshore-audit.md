# Nordic Offshore Audit

Finance reconciles the nordic offshore audit totals against the ledger at the end of each period.
Every change to a nordic offshore audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 12 |
| treaty ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Claims team.
