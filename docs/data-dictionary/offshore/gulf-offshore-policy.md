# Gulf Offshore Policy

Every change to a gulf offshore policy is written to the audit table with the user id and a timestamp.
Every change to a gulf offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |

Owner: Reinsurance team.
