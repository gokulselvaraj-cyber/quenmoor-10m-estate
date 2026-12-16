# Iberia1Broker Coverage

Every change to a iberia1broker coverage is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1broker coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 12 |
| created ts | ts | 26 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| status code | code | 3 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| line count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Finance team.
