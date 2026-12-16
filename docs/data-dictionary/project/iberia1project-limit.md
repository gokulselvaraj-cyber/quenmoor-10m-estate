# Iberia1Project Limit

The iberia1project limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1project limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 10 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |
| settlement date | date | 8 |
| created by | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| status code | code | 3 |

Owner: Reinsurance team.
