# Gulf Offshore Invoice

Every change to a gulf offshore invoice is written to the audit table with the user id and a timestamp.
Every change to a gulf offshore invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
