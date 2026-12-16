# Gulf Hull Voyage

Every change to a gulf hull voyage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf hull voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| line count | int | 5 |
| cargo class | code | 4 |

Owner: Finance team.
