# Apac Offshore Surveyor

Finance reconciles the apac offshore surveyor totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac offshore surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| priority | int | 3 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Claims team.
