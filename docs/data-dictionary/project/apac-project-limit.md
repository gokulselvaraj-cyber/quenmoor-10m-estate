# Apac Project Limit

The apac project limit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac project limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| project ref | str | 16 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| status code | code | 3 |
| currency code | code | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
