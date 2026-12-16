# Amer1Liability Carrier

Finance reconciles the amer1liability carrier totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1liability carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| country code | code | 2 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
