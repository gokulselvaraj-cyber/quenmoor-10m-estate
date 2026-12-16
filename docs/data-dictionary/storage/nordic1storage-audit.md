# Nordic1Storage Audit

Finance reconciles the nordic1storage audit totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1storage audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| contact email | str | 80 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
