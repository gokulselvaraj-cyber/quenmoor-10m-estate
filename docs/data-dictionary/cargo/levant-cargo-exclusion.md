# Levant Cargo Exclusion

The levant cargo exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant cargo exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
