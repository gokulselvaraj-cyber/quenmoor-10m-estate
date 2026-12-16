# Marine Peril

The marine peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open marine peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| net amount | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |

Owner: Finance team.
