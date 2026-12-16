# Baltic Broker Payment

Finance reconciles the baltic broker payment totals against the ledger at the end of each period.
Every change to a baltic broker payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| created by | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Finance team.
