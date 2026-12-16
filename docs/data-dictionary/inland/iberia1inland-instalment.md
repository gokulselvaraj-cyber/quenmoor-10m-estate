# Iberia1Inland Instalment

The iberia1inland instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1inland instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| line count | int | 5 |
| priority | int | 3 |
| container count | int | 5 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
