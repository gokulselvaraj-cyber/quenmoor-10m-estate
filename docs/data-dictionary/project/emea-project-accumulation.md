# Emea Project Accumulation

Finance reconciles the emea project accumulation totals against the ledger at the end of each period.
The emea project accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| container count | int | 5 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| broker ref | str | 14 |
| currency code | code | 3 |

Owner: Claims team.
