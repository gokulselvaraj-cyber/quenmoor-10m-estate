# Baltic1Liability Reserve

The nightly batch picks up open baltic1liability reserve records and carries them into the bordereau extract.
The baltic1liability reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| liability ref | str | 12 |
| country code | code | 2 |
| rate pct | dec | 7 |
| created by | str | 12 |
| effective date | date | 8 |
| peril code | code | 4 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
