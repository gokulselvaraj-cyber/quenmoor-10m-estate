# Levant Transit Payment

Every change to a levant transit payment is written to the audit table with the user id and a timestamp.
Every change to a levant transit payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 10 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| currency code | code | 3 |
| effective date | date | 8 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Finance team.
