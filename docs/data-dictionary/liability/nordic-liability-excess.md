# Nordic Liability Excess

Finance reconciles the nordic liability excess totals against the ledger at the end of each period.
The nightly batch picks up open nordic liability excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Claims team.
