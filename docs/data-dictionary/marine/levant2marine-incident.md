# Levant2Marine Incident

Finance reconciles the levant2marine incident totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2marine incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| vessel name | str | 40 |

Owner: Operations team.
