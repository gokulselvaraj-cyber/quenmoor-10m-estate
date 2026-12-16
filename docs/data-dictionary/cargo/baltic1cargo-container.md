# Baltic1Cargo Container

Finance reconciles the baltic1cargo container totals against the ledger at the end of each period.
The nightly batch picks up open baltic1cargo container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| sum insured | dec | 15 |
| priority | int | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Finance team.
