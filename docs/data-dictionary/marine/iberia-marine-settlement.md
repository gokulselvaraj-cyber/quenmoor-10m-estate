# Iberia Marine Settlement

Finance reconciles the iberia marine settlement totals against the ledger at the end of each period.
The nightly batch picks up open iberia marine settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| insured name | str | 60 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Operations team.
