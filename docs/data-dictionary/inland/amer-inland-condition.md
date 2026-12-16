# Amer Inland Condition

The nightly batch picks up open amer inland condition records and carries them into the bordereau extract.
Every change to a amer inland condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| line count | int | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Operations team.
