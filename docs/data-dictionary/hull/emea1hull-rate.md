# Emea1Hull Rate

Every change to a emea1hull rate is written to the audit table with the user id and a timestamp.
The emea1hull rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| line count | int | 5 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |

Owner: Claims team.
