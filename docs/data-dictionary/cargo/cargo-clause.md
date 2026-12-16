# Cargo Clause

Underwriting authority limits apply to the cargo clause; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the cargo clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| insured name | str | 60 |
| line count | int | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |

Owner: Operations team.
