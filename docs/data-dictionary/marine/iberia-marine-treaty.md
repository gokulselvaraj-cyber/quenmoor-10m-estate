# Iberia Marine Treaty

Every change to a iberia marine treaty is written to the audit table with the user id and a timestamp.
The iberia marine treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| container count | int | 5 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Claims team.
