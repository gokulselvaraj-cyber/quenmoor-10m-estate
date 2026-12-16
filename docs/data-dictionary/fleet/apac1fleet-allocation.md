# Apac1Fleet Allocation

The nightly batch picks up open apac1fleet allocation records and carries them into the bordereau extract.
The nightly batch picks up open apac1fleet allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| container count | int | 5 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Operations team.
