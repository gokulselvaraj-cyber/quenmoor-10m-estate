# Apac Fleet Certificate

The apac fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| peril code | code | 4 |
| status code | code | 3 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Finance team.
