# Baltic1Project Warranty

The nightly batch picks up open baltic1project warranty records and carries them into the bordereau extract.
The baltic1project warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 10 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| currency code | code | 3 |
| country code | code | 2 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Finance team.
