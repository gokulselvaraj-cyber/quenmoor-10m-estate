# Levant Transit Instalment

The levant transit instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant transit instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 12 |
| status code | code | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| line count | int | 5 |

Owner: Claims team.
