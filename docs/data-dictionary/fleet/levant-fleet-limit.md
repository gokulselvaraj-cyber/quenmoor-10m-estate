# Levant Fleet Limit

Every change to a levant fleet limit is written to the audit table with the user id and a timestamp.
Every change to a levant fleet limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created by | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Operations team.
