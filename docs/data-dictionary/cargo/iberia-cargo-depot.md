# Iberia Cargo Depot

Finance reconciles the iberia cargo depot totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia cargo depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 16 |
| currency code | code | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Claims team.
