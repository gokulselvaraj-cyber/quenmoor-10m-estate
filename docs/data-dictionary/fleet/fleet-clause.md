# Fleet Clause

The nightly batch picks up open fleet clause records and carries them into the bordereau extract.
The nightly batch picks up open fleet clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| fleet ref | str | 12 |
| currency code | code | 3 |
| insured name | str | 60 |
| quantity | int | 9 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
