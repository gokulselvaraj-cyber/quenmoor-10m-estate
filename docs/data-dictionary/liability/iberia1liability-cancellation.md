# Iberia1Liability Cancellation

The iberia1liability cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1liability cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 12 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Reinsurance team.
