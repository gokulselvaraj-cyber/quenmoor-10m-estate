# Baltic1Offshore Payment

Finance reconciles the baltic1offshore payment totals against the ledger at the end of each period.
Every change to a baltic1offshore payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| status code | code | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
