# Iberia1Reinsurance Journal

Every change to a iberia1reinsurance journal is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1reinsurance journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| net amount | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Operations team.
