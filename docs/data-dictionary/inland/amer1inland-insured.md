# Amer1Inland Insured

Finance reconciles the amer1inland insured totals against the ledger at the end of each period.
Every change to a amer1inland insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| effective date | date | 8 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Underwriting team.
