# Amer Marine Salvage

The nightly batch picks up open amer marine salvage records and carries them into the bordereau extract.
Finance reconciles the amer marine salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| currency code | code | 3 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Finance team.
