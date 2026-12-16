# Gulf1Liability Voyage

Every change to a gulf1liability voyage is written to the audit table with the user id and a timestamp.
Every change to a gulf1liability voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| currency code | code | 3 |
| effective date | date | 8 |
| insured name | str | 60 |

Owner: Finance team.
