# Nordic Offshore Ledger

Finance reconciles the nordic offshore ledger totals against the ledger at the end of each period.
The nightly batch picks up open nordic offshore ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Underwriting team.
