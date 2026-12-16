# Emea1Hull Salvage

Every change to a emea1hull salvage is written to the audit table with the user id and a timestamp.
Every change to a emea1hull salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 12 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| insured name | str | 60 |
| contact email | str | 80 |
| net amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Finance team.
