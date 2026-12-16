# Emea2Hull Journal

The emea2hull journal is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2hull journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Finance team.
