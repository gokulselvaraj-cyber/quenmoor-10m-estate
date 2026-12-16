# Nordic1Inland Quote

Finance reconciles the nordic1inland quote totals against the ledger at the end of each period.
The nordic1inland quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 10 |
| status code | code | 3 |
| line count | int | 5 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Reinsurance team.
