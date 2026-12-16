# Baltic Marine Cession

The baltic marine cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic marine cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| status code | code | 3 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |

Owner: Underwriting team.
