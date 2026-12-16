# Emea1Fleet Clause

The emea1fleet clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1fleet clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 10 |
| vessel name | str | 40 |
| container count | int | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| quantity | int | 9 |
| status code | code | 3 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |

Owner: Underwriting team.
