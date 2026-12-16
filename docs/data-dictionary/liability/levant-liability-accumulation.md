# Levant Liability Accumulation

Every change to a levant liability accumulation is written to the audit table with the user id and a timestamp.
Every change to a levant liability accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 12 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
