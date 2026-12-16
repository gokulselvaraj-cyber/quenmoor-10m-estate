# Baltic1Marine Voyage

The baltic1marine voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1marine voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| status code | code | 3 |
| remarks | str | 120 |
| expiry date | date | 8 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
