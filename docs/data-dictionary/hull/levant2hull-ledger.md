# Levant2Hull Ledger

The levant2hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
The levant2hull ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| port of discharge | str | 5 |

Owner: Operations team.
