# Baltic1Fleet Currency

Finance reconciles the baltic1fleet currency totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic1fleet currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 10 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
