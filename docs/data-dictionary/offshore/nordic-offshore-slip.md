# Nordic Offshore Slip

Every change to a nordic offshore slip is written to the audit table with the user id and a timestamp.
Every change to a nordic offshore slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Claims team.
