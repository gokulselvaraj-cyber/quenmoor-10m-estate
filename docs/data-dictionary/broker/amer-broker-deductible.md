# Amer Broker Deductible

The amer broker deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer broker deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 10 |
| created by | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Finance team.
