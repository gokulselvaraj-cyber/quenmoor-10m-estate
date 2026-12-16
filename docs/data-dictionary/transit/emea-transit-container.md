# Emea Transit Container

Every change to a emea transit container is written to the audit table with the user id and a timestamp.
The emea transit container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 12 |
| effective date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| container count | int | 5 |

Owner: Claims team.
