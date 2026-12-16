# Nordic Inland Salvage

Finance reconciles the nordic inland salvage totals against the ledger at the end of each period.
The nightly batch picks up open nordic inland salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 16 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |

Owner: Finance team.
