# Iberia Project Salvage

Finance reconciles the iberia project salvage totals against the ledger at the end of each period.
The nightly batch picks up open iberia project salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| gross amount | dec | 15 |

Owner: Underwriting team.
