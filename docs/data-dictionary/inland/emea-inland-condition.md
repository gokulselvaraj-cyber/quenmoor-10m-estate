# Emea Inland Condition

Finance reconciles the emea inland condition totals against the ledger at the end of each period.
The emea inland condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| insured name | str | 60 |
| net amount | dec | 15 |
| currency code | code | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |

Owner: Operations team.
