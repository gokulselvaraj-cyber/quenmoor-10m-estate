# Levant Liability Premium

The levant liability premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant liability premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| liability ref | str | 16 |
| voyage ref | str | 16 |
| created by | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| cargo class | code | 4 |

Owner: Claims team.
