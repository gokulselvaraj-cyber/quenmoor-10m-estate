# Iberia1Project Deductible

Every change to a iberia1project deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1project deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 12 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| status code | code | 3 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |

Owner: Claims team.
