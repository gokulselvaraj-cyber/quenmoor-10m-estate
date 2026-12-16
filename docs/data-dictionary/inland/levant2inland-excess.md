# Levant2Inland Excess

Finance reconciles the levant2inland excess totals against the ledger at the end of each period.
The levant2inland excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| line count | int | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
