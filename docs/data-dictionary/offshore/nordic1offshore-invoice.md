# Nordic1Offshore Invoice

Finance reconciles the nordic1offshore invoice totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1offshore invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| currency code | code | 3 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
