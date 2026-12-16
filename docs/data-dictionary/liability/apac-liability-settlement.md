# Apac Liability Settlement

The nightly batch picks up open apac liability settlement records and carries them into the bordereau extract.
Finance reconciles the apac liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| status code | code | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Reinsurance team.
