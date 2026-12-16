# Storage Route

The nightly batch picks up open storage route records and carries them into the bordereau extract.
The storage route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| currency code | code | 3 |

Owner: Finance team.
