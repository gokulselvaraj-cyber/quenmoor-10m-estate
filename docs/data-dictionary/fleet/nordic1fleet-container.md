# Nordic1Fleet Container

Underwriting authority limits apply to the nordic1fleet container; amounts above the limit go to a referral queue.
Finance reconciles the nordic1fleet container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| container count | int | 5 |
| quantity | int | 9 |
| created by | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |
| status code | code | 3 |

Owner: Underwriting team.
