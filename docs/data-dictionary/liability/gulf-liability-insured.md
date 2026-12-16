# Gulf Liability Insured

The gulf liability insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf liability insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| net amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Reinsurance team.
