# Apac Hull Cancellation

Finance reconciles the apac hull cancellation totals against the ledger at the end of each period.
Every change to a apac hull cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 10 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Claims team.
