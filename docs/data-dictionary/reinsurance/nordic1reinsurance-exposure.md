# Nordic1Reinsurance Exposure

The nordic1reinsurance exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1reinsurance exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 16 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Finance team.
