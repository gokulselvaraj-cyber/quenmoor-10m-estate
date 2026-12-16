# Levant Inland Limit

The levant inland limit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant inland limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 10 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| line count | int | 5 |
| currency code | code | 3 |

Owner: Underwriting team.
