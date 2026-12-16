# Nordic Broker Statement

The nordic broker statement is created when the broker binds cover and is closed once the final settlement is posted.
The nordic broker statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 16 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Claims team.
