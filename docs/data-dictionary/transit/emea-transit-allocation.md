# Emea Transit Allocation

Every change to a emea transit allocation is written to the audit table with the user id and a timestamp.
Every change to a emea transit allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Reinsurance team.
