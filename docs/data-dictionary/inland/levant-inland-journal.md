# Levant Inland Journal

Every change to a levant inland journal is written to the audit table with the user id and a timestamp.
The levant inland journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| line count | int | 5 |
| settlement date | date | 8 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| insured name | str | 60 |
| approved flag | bool | 1 |

Owner: Underwriting team.
