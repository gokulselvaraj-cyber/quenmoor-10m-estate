# Amer Broker Invoice

The amer broker invoice is created when the broker binds cover and is closed once the final settlement is posted.
The amer broker invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 10 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| container count | int | 5 |
| vessel name | str | 40 |

Owner: Reinsurance team.
