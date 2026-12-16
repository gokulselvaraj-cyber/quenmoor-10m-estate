# Baltic1Broker Quote

Every change to a baltic1broker quote is written to the audit table with the user id and a timestamp.
The baltic1broker quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 10 |
| approved flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |
| created by | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |

Owner: Underwriting team.
