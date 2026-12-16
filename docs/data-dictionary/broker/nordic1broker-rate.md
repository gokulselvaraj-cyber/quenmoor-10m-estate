# Nordic1Broker Rate

Every change to a nordic1broker rate is written to the audit table with the user id and a timestamp.
The nordic1broker rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| status code | code | 3 |
| contact email | str | 80 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| effective date | date | 8 |

Owner: Claims team.
