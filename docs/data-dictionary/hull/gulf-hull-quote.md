# Gulf Hull Quote

The gulf hull quote is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf hull quote totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Operations team.
