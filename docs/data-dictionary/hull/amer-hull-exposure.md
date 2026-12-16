# Amer Hull Exposure

Finance reconciles the amer hull exposure totals against the ledger at the end of each period.
The amer hull exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| priority | int | 3 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
