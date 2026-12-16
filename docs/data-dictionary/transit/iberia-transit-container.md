# Iberia Transit Container

Every change to a iberia transit container is written to the audit table with the user id and a timestamp.
The iberia transit container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| tax amount | dec | 13 |
| priority | int | 3 |
| container count | int | 5 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| port of loading | str | 5 |

Owner: Reinsurance team.
