# Project Treaty

Every change to a project treaty is written to the audit table with the user id and a timestamp.
Every change to a project treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 12 |
| remarks | str | 120 |
| container count | int | 5 |
| vessel name | str | 40 |
| country code | code | 2 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Operations team.
