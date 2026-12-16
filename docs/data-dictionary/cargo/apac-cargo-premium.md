# Apac Cargo Premium

Underwriting authority limits apply to the apac cargo premium; amounts above the limit go to a referral queue.
Finance reconciles the apac cargo premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Operations team.
