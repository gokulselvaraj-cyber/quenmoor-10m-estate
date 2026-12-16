# Baltic1Fleet Audit

Underwriting authority limits apply to the baltic1fleet audit; amounts above the limit go to a referral queue.
Finance reconciles the baltic1fleet audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| fleet ref | str | 16 |
| voyage ref | str | 16 |
| container count | int | 5 |
| priority | int | 3 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Reinsurance team.
