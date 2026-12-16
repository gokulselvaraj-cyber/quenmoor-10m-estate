# Levant2Marine Clause

Every change to a levant2marine clause is written to the audit table with the user id and a timestamp.
The levant2marine clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| line count | int | 5 |
| cargo class | code | 4 |
| currency code | code | 3 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
