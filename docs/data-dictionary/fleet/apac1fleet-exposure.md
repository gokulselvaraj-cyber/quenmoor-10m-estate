# Apac1Fleet Exposure

The apac1fleet exposure is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac1fleet exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| line count | int | 5 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| lien flag | bool | 1 |

Owner: Operations team.
