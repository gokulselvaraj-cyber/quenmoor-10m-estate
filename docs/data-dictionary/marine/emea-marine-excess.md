# Emea Marine Excess

The emea marine excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea marine excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 12 |
| insured name | str | 60 |
| created by | str | 12 |
| container count | int | 5 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Operations team.
