# Nordic Cargo Settlement

Finance reconciles the nordic cargo settlement totals against the ledger at the end of each period.
The nightly batch picks up open nordic cargo settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 16 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| country code | code | 2 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| remarks | str | 120 |
| quantity | int | 9 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
