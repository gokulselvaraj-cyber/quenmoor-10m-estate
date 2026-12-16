# Nordic1Storage Ledger

Finance reconciles the nordic1storage ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic1storage ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
