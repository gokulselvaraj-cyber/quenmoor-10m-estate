# Baltic1Hull Container

The nightly batch picks up open baltic1hull container records and carries them into the bordereau extract.
The baltic1hull container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| hull ref | str | 12 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| container count | int | 5 |
| created ts | ts | 26 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |

Owner: Finance team.
