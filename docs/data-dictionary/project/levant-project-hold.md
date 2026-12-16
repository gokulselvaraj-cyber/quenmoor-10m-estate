# Levant Project Hold

Every change to a levant project hold is written to the audit table with the user id and a timestamp.
The levant project hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| gross amount | dec | 15 |
| country code | code | 2 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| line count | int | 5 |

Owner: Finance team.
