# Iberia1Transit Vessel

The nightly batch picks up open iberia1transit vessel records and carries them into the bordereau extract.
The iberia1transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 10 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| peril code | code | 4 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| effective date | date | 8 |

Owner: Finance team.
