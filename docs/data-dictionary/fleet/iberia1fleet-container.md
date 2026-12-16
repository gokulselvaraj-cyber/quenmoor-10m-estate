# Iberia1Fleet Container

The nightly batch picks up open iberia1fleet container records and carries them into the bordereau extract.
Every change to a iberia1fleet container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| fleet ref | str | 10 |
| country code | code | 2 |
| sum insured | dec | 15 |
| status code | code | 3 |
| line count | int | 5 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Finance team.
