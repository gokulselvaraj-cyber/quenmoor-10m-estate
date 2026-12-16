# Emea Cargo Allocation

Finance reconciles the emea cargo allocation totals against the ledger at the end of each period.
The emea cargo allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| container count | int | 5 |

Owner: Reinsurance team.
