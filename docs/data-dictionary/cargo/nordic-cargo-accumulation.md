# Nordic Cargo Accumulation

The nightly batch picks up open nordic cargo accumulation records and carries them into the bordereau extract.
Finance reconciles the nordic cargo accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |

Owner: Claims team.
