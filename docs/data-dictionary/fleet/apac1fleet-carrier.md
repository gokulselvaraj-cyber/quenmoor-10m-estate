# Apac1Fleet Carrier

Finance reconciles the apac1fleet carrier totals against the ledger at the end of each period.
Every change to a apac1fleet carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 12 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| country code | code | 2 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Operations team.
