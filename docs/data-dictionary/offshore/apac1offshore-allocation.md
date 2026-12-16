# Apac1Offshore Allocation

The nightly batch picks up open apac1offshore allocation records and carries them into the bordereau extract.
Finance reconciles the apac1offshore allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| quantity | int | 9 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| container count | int | 5 |
| gross amount | dec | 15 |

Owner: Finance team.
