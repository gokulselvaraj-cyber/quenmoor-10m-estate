# Baltic1Reinsurance Currency

Every change to a baltic1reinsurance currency is written to the audit table with the user id and a timestamp.
The baltic1reinsurance currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| priority | int | 3 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Claims team.
