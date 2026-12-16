# Baltic Reinsurance Exposure

Every change to a baltic reinsurance exposure is written to the audit table with the user id and a timestamp.
The baltic reinsurance exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 16 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| container count | int | 5 |

Owner: Finance team.
