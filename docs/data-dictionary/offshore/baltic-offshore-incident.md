# Baltic Offshore Incident

Every change to a baltic offshore incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic offshore incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 10 |
| line count | int | 5 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Claims team.
