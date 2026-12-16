# Apac Project Claim

The nightly batch picks up open apac project claim records and carries them into the bordereau extract.
Finance reconciles the apac project claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| line count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| status code | code | 3 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
