# Baltic1Cargo Exclusion

The nightly batch picks up open baltic1cargo exclusion records and carries them into the bordereau extract.
Finance reconciles the baltic1cargo exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| container count | int | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| contact email | str | 80 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Underwriting team.
