# Apac1Transit Endorsement

Every change to a apac1transit endorsement is written to the audit table with the user id and a timestamp.
The apac1transit endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| created by | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Claims team.
