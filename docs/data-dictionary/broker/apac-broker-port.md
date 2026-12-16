# Apac Broker Port

Finance reconciles the apac broker port totals against the ledger at the end of each period.
Every change to a apac broker port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 12 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Operations team.
