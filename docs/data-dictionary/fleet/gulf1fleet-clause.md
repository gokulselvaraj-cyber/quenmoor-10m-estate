# Gulf1Fleet Clause

Finance reconciles the gulf1fleet clause totals against the ledger at the end of each period.
Every change to a gulf1fleet clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| status code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Underwriting team.
