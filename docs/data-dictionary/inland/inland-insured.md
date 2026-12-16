# Inland Insured

Finance reconciles the inland insured totals against the ledger at the end of each period.
The inland insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Underwriting team.
