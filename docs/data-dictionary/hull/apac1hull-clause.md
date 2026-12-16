# Apac1Hull Clause

Every change to a apac1hull clause is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1hull clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| remarks | str | 120 |

Owner: Finance team.
