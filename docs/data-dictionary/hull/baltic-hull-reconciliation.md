# Baltic Hull Reconciliation

Underwriting authority limits apply to the baltic hull reconciliation; amounts above the limit go to a referral queue.
Finance reconciles the baltic hull reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 10 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| country code | code | 2 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| peril code | code | 4 |

Owner: Claims team.
