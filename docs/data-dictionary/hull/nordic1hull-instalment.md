# Nordic1Hull Instalment

Finance reconciles the nordic1hull instalment totals against the ledger at the end of each period.
The nightly batch picks up open nordic1hull instalment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
