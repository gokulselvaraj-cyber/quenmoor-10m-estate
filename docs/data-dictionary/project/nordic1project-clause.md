# Nordic1Project Clause

The nightly batch picks up open nordic1project clause records and carries them into the bordereau extract.
Every change to a nordic1project clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| project ref | str | 12 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
