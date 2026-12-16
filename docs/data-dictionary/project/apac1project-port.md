# Apac1Project Port

Finance reconciles the apac1project port totals against the ledger at the end of each period.
The nightly batch picks up open apac1project port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
