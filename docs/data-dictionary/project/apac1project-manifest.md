# Apac1Project Manifest

Every change to a apac1project manifest is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1project manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 10 |
| created by | str | 12 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| status code | code | 3 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |

Owner: Operations team.
