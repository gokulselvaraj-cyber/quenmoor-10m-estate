# Nordic1Project Certificate

The nordic1project certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1project certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| country code | code | 2 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
