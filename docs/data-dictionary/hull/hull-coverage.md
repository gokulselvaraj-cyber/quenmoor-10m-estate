# Hull Coverage

The nightly batch picks up open hull coverage records and carries them into the bordereau extract.
The nightly batch picks up open hull coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| line count | int | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |

Owner: Operations team.
