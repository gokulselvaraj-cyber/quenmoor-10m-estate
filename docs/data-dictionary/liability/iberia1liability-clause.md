# Iberia1Liability Clause

Every change to a iberia1liability clause is written to the audit table with the user id and a timestamp.
Every change to a iberia1liability clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Underwriting team.
