# Nordic Inland Surveyor

Underwriting authority limits apply to the nordic inland surveyor; amounts above the limit go to a referral queue.
Finance reconciles the nordic inland surveyor totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 16 |
| net amount | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Operations team.
