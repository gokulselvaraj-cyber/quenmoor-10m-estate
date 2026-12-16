# Amer1Transit Payment

The amer1transit payment is created when the broker binds cover and is closed once the final settlement is posted.
The amer1transit payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |
| created by | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Claims team.
