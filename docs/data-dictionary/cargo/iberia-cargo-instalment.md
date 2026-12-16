# Iberia Cargo Instalment

The nightly batch picks up open iberia cargo instalment records and carries them into the bordereau extract.
Finance reconciles the iberia cargo instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Finance team.
