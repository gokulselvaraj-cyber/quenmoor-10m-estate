# Levant2Hull Surveyor

Underwriting authority limits apply to the levant2hull surveyor; amounts above the limit go to a referral queue.
Every change to a levant2hull surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| cargo class | code | 4 |
| priority | int | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| settlement date | date | 8 |

Owner: Finance team.
