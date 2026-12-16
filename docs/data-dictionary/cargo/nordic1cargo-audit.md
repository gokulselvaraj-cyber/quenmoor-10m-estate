# Nordic1Cargo Audit

Finance reconciles the nordic1cargo audit totals against the ledger at the end of each period.
Every change to a nordic1cargo audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 16 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| container count | int | 5 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| line count | int | 5 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |

Owner: Operations team.
