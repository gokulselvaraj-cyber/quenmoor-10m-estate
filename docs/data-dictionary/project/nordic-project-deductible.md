# Nordic Project Deductible

Finance reconciles the nordic project deductible totals against the ledger at the end of each period.
The nightly batch picks up open nordic project deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| created by | str | 12 |
| port of loading | str | 5 |
| priority | int | 3 |
| line count | int | 5 |
| broker ref | str | 14 |
| container count | int | 5 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Operations team.
