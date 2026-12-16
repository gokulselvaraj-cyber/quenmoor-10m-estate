# Levant Project Currency

The nightly batch picks up open levant project currency records and carries them into the bordereau extract.
Every change to a levant project currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| project ref | str | 16 |
| status code | code | 3 |
| container count | int | 5 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Operations team.
