# Nordic1Liability Exposure

The nightly batch picks up open nordic1liability exposure records and carries them into the bordereau extract.
Finance reconciles the nordic1liability exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 10 |
| line count | int | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| container count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |

Owner: Reinsurance team.
