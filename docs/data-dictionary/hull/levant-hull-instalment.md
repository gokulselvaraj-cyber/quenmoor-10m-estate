# Levant Hull Instalment

The nightly batch picks up open levant hull instalment records and carries them into the bordereau extract.
Every change to a levant hull instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| priority | int | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| status code | code | 3 |

Owner: Operations team.
