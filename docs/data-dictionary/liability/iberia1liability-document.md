# Iberia1Liability Document

The iberia1liability document is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1liability document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| liability ref | str | 10 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| status code | code | 3 |
| currency code | code | 3 |
| contact email | str | 80 |
| insured name | str | 60 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
