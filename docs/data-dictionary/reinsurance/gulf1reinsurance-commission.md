# Gulf1Reinsurance Commission

Finance reconciles the gulf1reinsurance commission totals against the ledger at the end of each period.
The gulf1reinsurance commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Finance team.
