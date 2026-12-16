# Iberia Liability Excess

The iberia liability excess is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia liability excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| currency code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
