# Inland Invoice

The inland invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the inland invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |

Owner: Claims team.
