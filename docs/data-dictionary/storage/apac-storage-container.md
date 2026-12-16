# Apac Storage Container

The apac storage container is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac storage container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |

Owner: Operations team.
