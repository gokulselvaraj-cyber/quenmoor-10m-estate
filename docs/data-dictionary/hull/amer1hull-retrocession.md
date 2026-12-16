# Amer1Hull Retrocession

The amer1hull retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1hull retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 16 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| container count | int | 5 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Operations team.
