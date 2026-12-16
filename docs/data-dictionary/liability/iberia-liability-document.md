# Iberia Liability Document

The iberia liability document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia liability document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 12 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| container count | int | 5 |

Owner: Underwriting team.
