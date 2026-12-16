# Emea Liability Incident

The emea liability incident is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea liability incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| line count | int | 5 |
| container count | int | 5 |
| country code | code | 2 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
