# Nordic Reinsurance Slip

The nordic reinsurance slip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic reinsurance slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| currency code | code | 3 |

Owner: Reinsurance team.
