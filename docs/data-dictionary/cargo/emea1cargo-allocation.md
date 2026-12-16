# Emea1Cargo Allocation

Every change to a emea1cargo allocation is written to the audit table with the user id and a timestamp.
The emea1cargo allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| currency code | code | 3 |
| effective date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| gross amount | dec | 15 |

Owner: Operations team.
