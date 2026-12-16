# Nordic1Project Treaty

Finance reconciles the nordic1project treaty totals against the ledger at the end of each period.
The nightly batch picks up open nordic1project treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Operations team.
