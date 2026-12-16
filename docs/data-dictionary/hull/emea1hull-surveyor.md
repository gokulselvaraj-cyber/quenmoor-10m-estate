# Emea1Hull Surveyor

Every change to a emea1hull surveyor is written to the audit table with the user id and a timestamp.
The emea1hull surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Claims team.
