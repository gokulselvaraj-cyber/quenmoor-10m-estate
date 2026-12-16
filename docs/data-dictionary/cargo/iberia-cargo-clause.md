# Iberia Cargo Clause

Underwriting authority limits apply to the iberia cargo clause; amounts above the limit go to a referral queue.
Finance reconciles the iberia cargo clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 16 |
| cargo class | code | 4 |
| contact email | str | 80 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| status code | code | 3 |
| updated ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Operations team.
