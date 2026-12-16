# Liability Rate

Every change to a liability rate is written to the audit table with the user id and a timestamp.
The liability rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| currency code | code | 3 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Underwriting team.
