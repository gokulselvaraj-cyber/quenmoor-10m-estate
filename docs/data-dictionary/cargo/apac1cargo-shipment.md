# Apac1Cargo Shipment

Underwriting authority limits apply to the apac1cargo shipment; amounts above the limit go to a referral queue.
Finance reconciles the apac1cargo shipment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |
| port of loading | str | 5 |
| remarks | str | 120 |
| status code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Underwriting team.
