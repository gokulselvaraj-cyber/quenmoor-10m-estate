# Apac1Cargo Peril

The nightly batch picks up open apac1cargo peril records and carries them into the bordereau extract.
Every change to a apac1cargo peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| cargo ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| contact email | str | 80 |

Owner: Operations team.
