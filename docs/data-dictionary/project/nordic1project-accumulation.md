# Nordic1Project Accumulation

Underwriting authority limits apply to the nordic1project accumulation; amounts above the limit go to a referral queue.
Finance reconciles the nordic1project accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| effective date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
