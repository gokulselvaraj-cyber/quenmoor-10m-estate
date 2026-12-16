# Emea2Hull Rate

Every change to a emea2hull rate is written to the audit table with the user id and a timestamp.
Every change to a emea2hull rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| expiry date | date | 8 |
| effective date | date | 8 |
| container count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| line count | int | 5 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Claims team.
