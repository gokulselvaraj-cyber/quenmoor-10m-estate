# Iberia1Hull Ledger

The iberia1hull ledger is created when the broker binds cover and is closed once the final settlement is posted.
The iberia1hull ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| created by | str | 12 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| line count | int | 5 |

Owner: Claims team.
