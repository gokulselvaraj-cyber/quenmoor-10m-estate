# Baltic1Inland Clause

The nightly batch picks up open baltic1inland clause records and carries them into the bordereau extract.
The baltic1inland clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Claims team.
