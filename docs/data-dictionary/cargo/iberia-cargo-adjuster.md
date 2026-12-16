# Iberia Cargo Adjuster

Every change to a iberia cargo adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia cargo adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| container count | int | 5 |
| broker ref | str | 14 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| voyage ref | str | 16 |

Owner: Finance team.
