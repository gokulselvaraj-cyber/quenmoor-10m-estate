# Levant Storage Limit

Every change to a levant storage limit is written to the audit table with the user id and a timestamp.
Every change to a levant storage limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| container count | int | 5 |
| broker ref | str | 14 |

Owner: Reinsurance team.
