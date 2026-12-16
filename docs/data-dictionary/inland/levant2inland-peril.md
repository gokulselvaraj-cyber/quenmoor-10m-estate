# Levant2Inland Peril

Finance reconciles the levant2inland peril totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2inland peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.
