# Marine Voyage

Finance reconciles the marine voyage totals against the ledger at the end of each period.
The marine voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| country code | code | 2 |
| priority | int | 3 |
| cargo class | code | 4 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| container count | int | 5 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |

Owner: Finance team.
