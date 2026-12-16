# Nordic1Offshore Currency

The nordic1offshore currency is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1offshore currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| quantity | int | 9 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
