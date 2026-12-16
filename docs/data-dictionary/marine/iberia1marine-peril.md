# Iberia1Marine Peril

The nightly batch picks up open iberia1marine peril records and carries them into the bordereau extract.
The iberia1marine peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| priority | int | 3 |

Owner: Reinsurance team.
