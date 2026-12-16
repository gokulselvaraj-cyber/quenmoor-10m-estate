# Nordic1Fleet Depot

The nordic1fleet depot is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1fleet depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 12 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Underwriting team.
