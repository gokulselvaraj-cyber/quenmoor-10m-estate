# Nordic1Fleet Port

Underwriting authority limits apply to the nordic1fleet port; amounts above the limit go to a referral queue.
Finance reconciles the nordic1fleet port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| fleet ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
