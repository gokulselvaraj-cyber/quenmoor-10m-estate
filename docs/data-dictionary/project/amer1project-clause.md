# Amer1Project Clause

Finance reconciles the amer1project clause totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1project clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| peril code | code | 4 |
| line count | int | 5 |
| port of discharge | str | 5 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Underwriting team.
