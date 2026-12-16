# Emea2Cargo Cession

Finance reconciles the emea2cargo cession totals against the ledger at the end of each period.
The emea2cargo cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Claims team.
