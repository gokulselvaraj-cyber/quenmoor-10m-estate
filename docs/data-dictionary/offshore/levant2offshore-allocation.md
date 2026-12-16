# Levant2Offshore Allocation

Finance reconciles the levant2offshore allocation totals against the ledger at the end of each period.
The levant2offshore allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Claims team.
