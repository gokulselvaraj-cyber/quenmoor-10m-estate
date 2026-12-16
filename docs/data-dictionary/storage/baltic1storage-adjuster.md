# Baltic1Storage Adjuster

Underwriting authority limits apply to the baltic1storage adjuster; amounts above the limit go to a referral queue.
Finance reconciles the baltic1storage adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| created by | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Claims team.
