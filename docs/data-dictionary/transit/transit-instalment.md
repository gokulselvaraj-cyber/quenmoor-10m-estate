# Transit Instalment

The nightly batch picks up open transit instalment records and carries them into the bordereau extract.
Finance reconciles the transit instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| container count | int | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Finance team.
