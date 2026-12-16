# Emea1Offshore Clause

The emea1offshore clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1offshore clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| currency code | code | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
