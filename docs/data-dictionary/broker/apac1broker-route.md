# Apac1Broker Route

Every change to a apac1broker route is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1broker route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Finance team.
