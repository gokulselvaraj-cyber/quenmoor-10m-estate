# Emea2Transit Exposure

The emea2transit exposure is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2transit exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Operations team.
