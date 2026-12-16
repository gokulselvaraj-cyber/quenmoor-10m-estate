# Iberia Offshore Claim

Every change to a iberia offshore claim is written to the audit table with the user id and a timestamp.
Every change to a iberia offshore claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 16 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| remarks | str | 120 |
| net amount | dec | 15 |
| status code | code | 3 |
| approved flag | bool | 1 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Claims team.
