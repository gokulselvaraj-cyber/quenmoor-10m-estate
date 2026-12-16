# Apac Hull Incident

The nightly batch picks up open apac hull incident records and carries them into the bordereau extract.
Finance reconciles the apac hull incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Operations team.
