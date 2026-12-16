# Levant2Project Renewal

Every change to a levant2project renewal is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2project renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| settlement date | date | 8 |
| priority | int | 3 |
| peril code | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |

Owner: Reinsurance team.
