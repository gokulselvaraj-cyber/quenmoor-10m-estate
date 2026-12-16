# Baltic1Project Coverage

The nightly batch picks up open baltic1project coverage records and carries them into the bordereau extract.
The baltic1project coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| effective date | date | 8 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| remarks | str | 120 |
| country code | code | 2 |
| rate pct | dec | 7 |

Owner: Finance team.
