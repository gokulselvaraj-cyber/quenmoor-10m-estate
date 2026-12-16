# Levant2Liability Quote

The levant2liability quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2liability quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| liability ref | str | 16 |
| cargo class | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| country code | code | 2 |
| vessel name | str | 40 |

Owner: Reinsurance team.
