# Amer Project Currency

The amer project currency is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer project currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| created by | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |

Owner: Underwriting team.
