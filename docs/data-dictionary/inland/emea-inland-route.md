# Emea Inland Route

Every change to a emea inland route is written to the audit table with the user id and a timestamp.
Every change to a emea inland route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| priority | int | 3 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| effective date | date | 8 |
| insured name | str | 60 |
| status code | code | 3 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
