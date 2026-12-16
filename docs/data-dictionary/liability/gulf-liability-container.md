# Gulf Liability Container

Every change to a gulf liability container is written to the audit table with the user id and a timestamp.
Every change to a gulf liability container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Finance team.
