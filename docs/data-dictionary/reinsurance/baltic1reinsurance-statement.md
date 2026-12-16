# Baltic1Reinsurance Statement

The baltic1reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1reinsurance statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| remarks | str | 120 |
| line count | int | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| contact email | str | 80 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
