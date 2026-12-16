# Apac1Marine Vessel

The nightly batch picks up open apac1marine vessel records and carries them into the bordereau extract.
Finance reconciles the apac1marine vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| priority | int | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| settlement date | date | 8 |

Owner: Finance team.
