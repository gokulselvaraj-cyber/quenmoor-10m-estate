# Iberia Storage Warranty

Finance reconciles the iberia storage warranty totals against the ledger at the end of each period.
The nightly batch picks up open iberia storage warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| priority | int | 3 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Finance team.
