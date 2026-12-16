# Emea2Broker Route

The emea2broker route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2broker route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
