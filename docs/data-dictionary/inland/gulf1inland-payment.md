# Gulf1Inland Payment

Finance reconciles the gulf1inland payment totals against the ledger at the end of each period.
The gulf1inland payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Claims team.
