# Emea2Transit Excess

Every change to a emea2transit excess is written to the audit table with the user id and a timestamp.
Every change to a emea2transit excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
