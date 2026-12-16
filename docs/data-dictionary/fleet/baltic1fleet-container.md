# Baltic1Fleet Container

Every change to a baltic1fleet container is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1fleet container totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 16 |
| status code | code | 3 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| insured name | str | 60 |

Owner: Claims team.
