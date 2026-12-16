# Levant Hull Policy

The levant hull policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant hull policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| hull ref | str | 16 |
| remarks | str | 120 |
| status code | code | 3 |
| created by | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
