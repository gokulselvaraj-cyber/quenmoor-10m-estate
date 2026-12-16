# Emea2Broker Excess

The emea2broker excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2broker excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| status code | code | 3 |
| priority | int | 3 |
| created ts | ts | 26 |
| insured name | str | 60 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Claims team.
