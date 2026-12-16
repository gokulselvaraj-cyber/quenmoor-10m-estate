# Nordic Liability Recovery

The nightly batch picks up open nordic liability recovery records and carries them into the bordereau extract.
Finance reconciles the nordic liability recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 16 |
| country code | code | 2 |
| quantity | int | 9 |
| line count | int | 5 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Reinsurance team.
