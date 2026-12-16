# Nordic Project Container

Every change to a nordic project container is written to the audit table with the user id and a timestamp.
Every change to a nordic project container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| insured name | str | 60 |
| expiry date | date | 8 |
| effective date | date | 8 |
| peril code | code | 4 |
| priority | int | 3 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Finance team.
