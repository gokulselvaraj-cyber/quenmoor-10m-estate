# Gulf Hull Manifest

Every change to a gulf hull manifest is written to the audit table with the user id and a timestamp.
The gulf hull manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| port of loading | str | 5 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| cargo class | code | 4 |

Owner: Finance team.
