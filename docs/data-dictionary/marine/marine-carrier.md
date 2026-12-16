# Marine Carrier

The marine carrier is created when the broker binds cover and is closed once the final settlement is posted.
The marine carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| marine ref | str | 10 |
| currency code | code | 3 |
| priority | int | 3 |
| line count | int | 5 |
| port of discharge | str | 5 |
| country code | code | 2 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Finance team.
