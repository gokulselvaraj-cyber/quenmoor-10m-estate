# Amer Reinsurance Carrier

The nightly batch picks up open amer reinsurance carrier records and carries them into the bordereau extract.
Finance reconciles the amer reinsurance carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 12 |
| effective date | date | 8 |
| line count | int | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Operations team.
