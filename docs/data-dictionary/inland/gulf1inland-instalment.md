# Gulf1Inland Instalment

Every change to a gulf1inland instalment is written to the audit table with the user id and a timestamp.
Every change to a gulf1inland instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 16 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| net amount | dec | 15 |
| settlement date | date | 8 |

Owner: Finance team.
