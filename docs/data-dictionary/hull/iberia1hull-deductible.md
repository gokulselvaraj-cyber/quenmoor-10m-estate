# Iberia1Hull Deductible

The nightly batch picks up open iberia1hull deductible records and carries them into the bordereau extract.
The iberia1hull deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| approved flag | bool | 1 |

Owner: Finance team.
