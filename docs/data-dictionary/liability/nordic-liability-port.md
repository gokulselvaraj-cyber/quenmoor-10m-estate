# Nordic Liability Port

Underwriting authority limits apply to the nordic liability port; amounts above the limit go to a referral queue.
Finance reconciles the nordic liability port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| created ts | ts | 26 |
| created by | str | 12 |

Owner: Operations team.
