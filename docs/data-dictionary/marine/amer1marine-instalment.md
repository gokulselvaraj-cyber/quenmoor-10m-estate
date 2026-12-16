# Amer1Marine Instalment

Finance reconciles the amer1marine instalment totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Finance team.
