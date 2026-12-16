# Levant2Fleet Coverage

The nightly batch picks up open levant2fleet coverage records and carries them into the bordereau extract.
Every change to a levant2fleet coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 16 |
| created by | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| priority | int | 3 |
| surveyor ref | str | 12 |

Owner: Claims team.
