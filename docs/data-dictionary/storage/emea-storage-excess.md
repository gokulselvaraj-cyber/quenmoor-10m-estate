# Emea Storage Excess

Every change to a emea storage excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea storage excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| container count | int | 5 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
