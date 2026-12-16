# Nordic Fleet Peril

The nordic fleet peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic fleet peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| currency code | code | 3 |

Owner: Claims team.
