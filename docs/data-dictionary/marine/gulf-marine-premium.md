# Gulf Marine Premium

Finance reconciles the gulf marine premium totals against the ledger at the end of each period.
The nightly batch picks up open gulf marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
