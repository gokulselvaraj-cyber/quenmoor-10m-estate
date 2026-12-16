# Apac Inland Hold

Finance reconciles the apac inland hold totals against the ledger at the end of each period.
Every change to a apac inland hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| settlement date | date | 8 |
| contact email | str | 80 |
| currency code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Finance team.
