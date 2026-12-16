# Baltic Inland Recovery

The nightly batch picks up open baltic inland recovery records and carries them into the bordereau extract.
The baltic inland recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 16 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| peril code | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
