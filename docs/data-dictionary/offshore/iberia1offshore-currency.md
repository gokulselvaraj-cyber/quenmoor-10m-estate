# Iberia1Offshore Currency

Every change to a iberia1offshore currency is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1offshore currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| offshore ref | str | 10 |
| quantity | int | 9 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Operations team.
