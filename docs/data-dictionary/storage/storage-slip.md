# Storage Slip

Every change to a storage slip is written to the audit table with the user id and a timestamp.
The storage slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Claims team.
