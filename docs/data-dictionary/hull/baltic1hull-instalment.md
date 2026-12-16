# Baltic1Hull Instalment

The baltic1hull instalment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the baltic1hull instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| insured name | str | 60 |
| created by | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Finance team.
