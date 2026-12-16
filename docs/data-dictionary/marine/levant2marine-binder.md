# Levant2Marine Binder

The nightly batch picks up open levant2marine binder records and carries them into the bordereau extract.
Every change to a levant2marine binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| container count | int | 5 |
| port of loading | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| created by | str | 12 |
| vessel name | str | 40 |
| expiry date | date | 8 |

Owner: Operations team.
