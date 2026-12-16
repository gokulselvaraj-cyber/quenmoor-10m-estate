# Levant Storage Ledger

The levant storage ledger is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant storage ledger totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| priority | int | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| container count | int | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Reinsurance team.
