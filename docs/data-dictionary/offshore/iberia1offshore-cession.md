# Iberia1Offshore Cession

Every change to a iberia1offshore cession is written to the audit table with the user id and a timestamp.
The iberia1offshore cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| contact email | str | 80 |
| net amount | dec | 15 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
