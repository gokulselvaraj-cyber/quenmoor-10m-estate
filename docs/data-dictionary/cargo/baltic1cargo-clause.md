# Baltic1Cargo Clause

Underwriting authority limits apply to the baltic1cargo clause; amounts above the limit go to a referral queue.
Finance reconciles the baltic1cargo clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Operations team.
