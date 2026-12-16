# Gulf1Project Audit

Finance reconciles the gulf1project audit totals against the ledger at the end of each period.
The gulf1project audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
