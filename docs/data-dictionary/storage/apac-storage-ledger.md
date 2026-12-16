# Apac Storage Ledger

Finance reconciles the apac storage ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac storage ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| net amount | dec | 15 |

Owner: Finance team.
