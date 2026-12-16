# Gulf1Project Incident

Finance reconciles the gulf1project incident totals against the ledger at the end of each period.
Every change to a gulf1project incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 10 |
| remarks | str | 120 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| net amount | dec | 15 |

Owner: Finance team.
