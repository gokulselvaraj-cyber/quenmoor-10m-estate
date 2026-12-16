# Levant Cargo Cancellation

Finance reconciles the levant cargo cancellation totals against the ledger at the end of each period.
The nightly batch picks up open levant cargo cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| port of loading | str | 5 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Finance team.
