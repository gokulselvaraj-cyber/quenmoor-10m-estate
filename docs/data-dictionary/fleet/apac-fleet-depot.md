# Apac Fleet Depot

The nightly batch picks up open apac fleet depot records and carries them into the bordereau extract.
The apac fleet depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 16 |
| peril code | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Finance team.
