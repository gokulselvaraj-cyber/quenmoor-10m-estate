# Emea1Fleet Vessel

Every change to a emea1fleet vessel is written to the audit table with the user id and a timestamp.
The emea1fleet vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Claims team.
