# Emea Marine Manifest

Every change to a emea marine manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea marine manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| country code | code | 2 |
| contact email | str | 80 |
| created ts | ts | 26 |
| quantity | int | 9 |
| container count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |

Owner: Finance team.
