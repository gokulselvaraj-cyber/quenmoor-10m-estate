# Iberia Cargo Audit

The nightly batch picks up open iberia cargo audit records and carries them into the bordereau extract.
Every change to a iberia cargo audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 16 |
| created by | str | 12 |
| created ts | ts | 26 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| port of loading | str | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Finance team.
