# Nordic Marine Exclusion

Finance reconciles the nordic marine exclusion totals against the ledger at the end of each period.
The nightly batch picks up open nordic marine exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Claims team.
