# Emea Project Vessel

The nightly batch picks up open emea project vessel records and carries them into the bordereau extract.
The emea project vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 16 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |

Owner: Finance team.
