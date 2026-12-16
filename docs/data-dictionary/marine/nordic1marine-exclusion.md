# Nordic1Marine Exclusion

Finance reconciles the nordic1marine exclusion totals against the ledger at the end of each period.
The nightly batch picks up open nordic1marine exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| insured name | str | 60 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Underwriting team.
