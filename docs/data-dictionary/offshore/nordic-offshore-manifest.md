# Nordic Offshore Manifest

Finance reconciles the nordic offshore manifest totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic offshore manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Claims team.
