# Baltic1Liability Cancellation

Finance reconciles the baltic1liability cancellation totals against the ledger at the end of each period.
The baltic1liability cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| broker ref | str | 14 |
| effective date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
