# Baltic1Cargo Currency

The nightly batch picks up open baltic1cargo currency records and carries them into the bordereau extract.
The nightly batch picks up open baltic1cargo currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| country code | code | 2 |
| line count | int | 5 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |

Owner: Finance team.
