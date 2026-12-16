# Amer Hull Surveyor

Finance reconciles the amer hull surveyor totals against the ledger at the end of each period.
The amer hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| container count | int | 5 |
| created by | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Operations team.
