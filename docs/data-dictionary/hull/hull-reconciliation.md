# Hull Reconciliation

Finance reconciles the hull reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the hull reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Claims team.
