# Emea1Storage Payment

The emea1storage payment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1storage payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
