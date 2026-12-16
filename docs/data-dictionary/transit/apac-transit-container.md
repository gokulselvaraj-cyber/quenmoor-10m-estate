# Apac Transit Container

Every change to a apac transit container is written to the audit table with the user id and a timestamp.
Every change to a apac transit container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| settlement date | date | 8 |
| country code | code | 2 |
| remarks | str | 120 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
