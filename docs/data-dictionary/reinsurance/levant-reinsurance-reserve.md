# Levant Reinsurance Reserve

The levant reinsurance reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant reinsurance reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Claims team.
