# Levant2Transit Clause

The levant2transit clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2transit clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 10 |
| approved flag | bool | 1 |
| container count | int | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |

Owner: Operations team.
