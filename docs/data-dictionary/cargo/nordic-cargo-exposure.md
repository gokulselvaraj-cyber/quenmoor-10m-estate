# Nordic Cargo Exposure

The nordic cargo exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nordic cargo exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 16 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
