# Emea1Broker Container

Every change to a emea1broker container is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1broker container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| status code | code | 3 |
| remarks | str | 120 |
| priority | int | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Finance team.
