# Baltic1Reinsurance Rate

Finance reconciles the baltic1reinsurance rate totals against the ledger at the end of each period.
The baltic1reinsurance rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| reinsurance ref | str | 12 |
| settlement date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| country code | code | 2 |

Owner: Claims team.
