# Gulf1Liability Instalment

The nightly batch picks up open gulf1liability instalment records and carries them into the bordereau extract.
Finance reconciles the gulf1liability instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 10 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| line count | int | 5 |
| broker ref | str | 14 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| country code | code | 2 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Finance team.
