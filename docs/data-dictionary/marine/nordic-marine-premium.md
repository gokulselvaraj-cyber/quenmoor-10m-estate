# Nordic Marine Premium

Finance reconciles the nordic marine premium totals against the ledger at the end of each period.
The nightly batch picks up open nordic marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Finance team.
