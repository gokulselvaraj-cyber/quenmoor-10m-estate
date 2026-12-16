# Gulf Inland Recovery

The nightly batch picks up open gulf inland recovery records and carries them into the bordereau extract.
The gulf inland recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |

Owner: Finance team.
