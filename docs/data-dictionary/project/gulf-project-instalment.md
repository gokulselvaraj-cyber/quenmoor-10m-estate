# Gulf Project Instalment

The nightly batch picks up open gulf project instalment records and carries them into the bordereau extract.
Finance reconciles the gulf project instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| status code | code | 3 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| contact email | str | 80 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
