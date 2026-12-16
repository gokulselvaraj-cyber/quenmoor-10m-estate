# Emea2Transit Ledger

Finance reconciles the emea2transit ledger totals against the ledger at the end of each period.
The emea2transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
