# Iberia Project Reserve

The iberia project reserve is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia project reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
