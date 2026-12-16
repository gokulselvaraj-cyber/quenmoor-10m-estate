# Apac1Marine Payment

The nightly batch picks up open apac1marine payment records and carries them into the bordereau extract.
Finance reconciles the apac1marine payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Finance team.
