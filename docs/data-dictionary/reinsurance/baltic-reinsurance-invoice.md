# Baltic Reinsurance Invoice

The baltic reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| created by | str | 12 |
| container count | int | 5 |
| country code | code | 2 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Finance team.
