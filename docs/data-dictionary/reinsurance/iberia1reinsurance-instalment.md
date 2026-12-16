# Iberia1Reinsurance Instalment

The iberia1reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1reinsurance instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Operations team.
