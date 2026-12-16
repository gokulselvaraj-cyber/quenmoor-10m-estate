# Iberia Marine Endorsement

The iberia marine endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia marine endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| container count | int | 5 |
| created by | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| contact email | str | 80 |
| vessel name | str | 40 |

Owner: Finance team.
