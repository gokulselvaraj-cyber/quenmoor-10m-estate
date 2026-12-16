# Iberia Reinsurance Exposure

The iberia reinsurance exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 12 |
| gross amount | dec | 15 |
| priority | int | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Finance team.
