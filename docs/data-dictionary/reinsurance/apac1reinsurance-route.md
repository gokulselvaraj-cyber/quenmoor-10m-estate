# Apac1Reinsurance Route

Every change to a apac1reinsurance route is written to the audit table with the user id and a timestamp.
Every change to a apac1reinsurance route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| currency code | code | 3 |
| vessel name | str | 40 |
| updated ts | ts | 26 |

Owner: Underwriting team.
