# Amer Project Binder

Every change to a amer project binder is written to the audit table with the user id and a timestamp.
The amer project binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 10 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Operations team.
