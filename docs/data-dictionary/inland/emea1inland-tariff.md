# Emea1Inland Tariff

Every change to a emea1inland tariff is written to the audit table with the user id and a timestamp.
The emea1inland tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| broker ref | str | 14 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| priority | int | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |

Owner: Reinsurance team.
