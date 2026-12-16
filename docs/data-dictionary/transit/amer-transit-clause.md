# Amer Transit Clause

The amer transit clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer transit clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 12 |
| vessel name | str | 40 |
| created by | str | 12 |
| container count | int | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| settlement date | date | 8 |
| contact email | str | 80 |
| line count | int | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| currency code | code | 3 |
| voyage ref | str | 16 |

Owner: Finance team.
