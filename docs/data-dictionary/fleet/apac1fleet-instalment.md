# Apac1Fleet Instalment

Finance reconciles the apac1fleet instalment totals against the ledger at the end of each period.
The nightly batch picks up open apac1fleet instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| container count | int | 5 |
| priority | int | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Operations team.
