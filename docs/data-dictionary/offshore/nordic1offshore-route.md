# Nordic1Offshore Route

The nordic1offshore route is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1offshore route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| offshore ref | str | 10 |
| contact email | str | 80 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| created by | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| port of loading | str | 5 |
| peril code | code | 4 |
| line count | int | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
