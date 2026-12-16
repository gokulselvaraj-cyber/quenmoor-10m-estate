# Iberia1Marine Clause

The nightly batch picks up open iberia1marine clause records and carries them into the bordereau extract.
Every change to a iberia1marine clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| currency code | code | 3 |
| settlement date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Operations team.
