# Nordic Storage Vessel

Finance reconciles the nordic storage vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic storage vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
