# Emea1Cargo Currency

Finance reconciles the emea1cargo currency totals against the ledger at the end of each period.
The nightly batch picks up open emea1cargo currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 10 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
