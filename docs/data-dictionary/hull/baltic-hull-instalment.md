# Baltic Hull Instalment

Finance reconciles the baltic hull instalment totals against the ledger at the end of each period.
The baltic hull instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Claims team.
