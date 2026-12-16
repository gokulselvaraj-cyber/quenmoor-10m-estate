# Levant Storage Warranty

The nightly batch picks up open levant storage warranty records and carries them into the bordereau extract.
Finance reconciles the levant storage warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| peril code | code | 4 |
| broker ref | str | 14 |

Owner: Finance team.
