# Gulf1Cargo Peril

Underwriting authority limits apply to the gulf1cargo peril; amounts above the limit go to a referral queue.
Finance reconciles the gulf1cargo peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
