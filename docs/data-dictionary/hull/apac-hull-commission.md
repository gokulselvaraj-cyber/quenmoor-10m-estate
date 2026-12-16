# Apac Hull Commission

The nightly batch picks up open apac hull commission records and carries them into the bordereau extract.
The nightly batch picks up open apac hull commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| contact email | str | 80 |
| container count | int | 5 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| created by | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |

Owner: Claims team.
