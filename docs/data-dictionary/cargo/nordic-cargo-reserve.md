# Nordic Cargo Reserve

Underwriting authority limits apply to the nordic cargo reserve; amounts above the limit go to a referral queue.
Finance reconciles the nordic cargo reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| cargo ref | str | 16 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Operations team.
