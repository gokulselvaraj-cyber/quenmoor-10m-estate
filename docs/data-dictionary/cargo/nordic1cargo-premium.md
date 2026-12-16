# Nordic1Cargo Premium

Finance reconciles the nordic1cargo premium totals against the ledger at the end of each period.
The nordic1cargo premium is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| contact email | str | 80 |
| currency code | code | 3 |
| country code | code | 2 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| line count | int | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Underwriting team.
