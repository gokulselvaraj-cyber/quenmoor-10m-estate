# Nordic Broker Rate

Underwriting authority limits apply to the nordic broker rate; amounts above the limit go to a referral queue.
Finance reconciles the nordic broker rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| created by | str | 12 |
| status code | code | 3 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |

Owner: Claims team.
