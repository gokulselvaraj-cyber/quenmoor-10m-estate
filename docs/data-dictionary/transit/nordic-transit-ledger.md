# Nordic Transit Ledger

Finance reconciles the nordic transit ledger totals against the ledger at the end of each period.
The nordic transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Underwriting team.
