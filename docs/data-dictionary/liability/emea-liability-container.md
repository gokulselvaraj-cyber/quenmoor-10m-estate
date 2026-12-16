# Emea Liability Container

Every change to a emea liability container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea liability container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| liability ref | str | 16 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| status code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |
| created ts | ts | 26 |
| remarks | str | 120 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Operations team.
