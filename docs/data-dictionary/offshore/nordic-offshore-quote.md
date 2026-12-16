# Nordic Offshore Quote

Finance reconciles the nordic offshore quote totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| offshore ref | str | 16 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Underwriting team.
