# Gulf Cargo Lineslip

Underwriting authority limits apply to the gulf cargo lineslip; amounts above the limit go to a referral queue.
Every change to a gulf cargo lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Claims team.
