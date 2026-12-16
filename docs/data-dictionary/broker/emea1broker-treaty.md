# Emea1Broker Treaty

Every change to a emea1broker treaty is written to the audit table with the user id and a timestamp.
The emea1broker treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| broker ref | str | 10 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| container count | int | 5 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Operations team.
