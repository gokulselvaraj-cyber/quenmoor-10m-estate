# Amer Hull Adjuster

Every change to a amer hull adjuster is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer hull adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| currency code | code | 3 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |

Owner: Operations team.
