# Levant2Project Warranty

Every change to a levant2project warranty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant2project warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 12 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
