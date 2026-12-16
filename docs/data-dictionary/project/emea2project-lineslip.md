# Emea2Project Lineslip

The emea2project lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2project lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| peril code | code | 4 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
