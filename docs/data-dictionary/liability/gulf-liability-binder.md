# Gulf Liability Binder

Finance reconciles the gulf liability binder totals against the ledger at the end of each period.
The gulf liability binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| broker ref | str | 14 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Reinsurance team.
