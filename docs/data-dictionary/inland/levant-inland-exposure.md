# Levant Inland Exposure

Finance reconciles the levant inland exposure totals against the ledger at the end of each period.
The nightly batch picks up open levant inland exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| country code | code | 2 |
| rate pct | dec | 7 |
| container count | int | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |

Owner: Underwriting team.
