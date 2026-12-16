# Iberia1Cargo Peril

Finance reconciles the iberia1cargo peril totals against the ledger at the end of each period.
The nightly batch picks up open iberia1cargo peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Underwriting team.
