# Emea Storage Journal

The emea storage journal is created when the broker binds cover and is closed once the final settlement is posted.
The emea storage journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| priority | int | 3 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| effective date | date | 8 |
| line count | int | 5 |
| cargo class | code | 4 |
| container count | int | 5 |
| deductible amount | dec | 15 |

Owner: Operations team.
