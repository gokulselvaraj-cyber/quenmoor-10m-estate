# Amer Transit Binder

Finance reconciles the amer transit binder totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer transit binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Operations team.
