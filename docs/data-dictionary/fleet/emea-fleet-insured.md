# Emea Fleet Insured

Every change to a emea fleet insured is written to the audit table with the user id and a timestamp.
Every change to a emea fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| status code | code | 3 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| line count | int | 5 |
| contact email | str | 80 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Underwriting team.
