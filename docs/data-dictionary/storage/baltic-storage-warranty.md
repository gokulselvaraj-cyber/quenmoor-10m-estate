# Baltic Storage Warranty

Every change to a baltic storage warranty is written to the audit table with the user id and a timestamp.
Every change to a baltic storage warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| currency code | code | 3 |
| net amount | dec | 15 |
| contact email | str | 80 |
| cargo class | code | 4 |
| insured name | str | 60 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Operations team.
