# Apac1Marine Policy

Every change to a apac1marine policy is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1marine policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| cargo class | code | 4 |

Owner: Operations team.
