# Amer Fleet Commission

The amer fleet commission is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer fleet commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 10 |
| contact email | str | 80 |
| currency code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Claims team.
