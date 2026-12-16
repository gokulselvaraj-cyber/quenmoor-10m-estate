# Amer Storage Quote

The nightly batch picks up open amer storage quote records and carries them into the bordereau extract.
Finance reconciles the amer storage quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Finance team.
