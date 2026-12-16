# Baltic Transit Recovery

Finance reconciles the baltic transit recovery totals against the ledger at the end of each period.
The nightly batch picks up open baltic transit recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Finance team.
