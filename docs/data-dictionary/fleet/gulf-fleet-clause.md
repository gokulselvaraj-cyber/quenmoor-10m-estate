# Gulf Fleet Clause

Finance reconciles the gulf fleet clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf fleet clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| remarks | str | 120 |
| settlement date | date | 8 |
| status code | code | 3 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
