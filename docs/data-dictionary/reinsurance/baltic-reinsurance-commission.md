# Baltic Reinsurance Commission

Finance reconciles the baltic reinsurance commission totals against the ledger at the end of each period.
Every change to a baltic reinsurance commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| container count | int | 5 |
| remarks | str | 120 |
| vessel name | str | 40 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |

Owner: Finance team.
