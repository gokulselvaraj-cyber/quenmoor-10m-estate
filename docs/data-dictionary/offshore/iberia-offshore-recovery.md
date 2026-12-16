# Iberia Offshore Recovery

The nightly batch picks up open iberia offshore recovery records and carries them into the bordereau extract.
Finance reconciles the iberia offshore recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |

Owner: Operations team.
