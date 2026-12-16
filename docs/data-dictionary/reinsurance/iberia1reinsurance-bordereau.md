# Iberia1Reinsurance Bordereau

Every change to a iberia1reinsurance bordereau is written to the audit table with the user id and a timestamp.
The iberia1reinsurance bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| insured name | str | 60 |

Owner: Claims team.
