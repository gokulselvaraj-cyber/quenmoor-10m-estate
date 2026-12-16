# Levant2Cargo Journal

The levant2cargo journal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2cargo journal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| priority | int | 3 |
| quantity | int | 9 |
| peril code | code | 4 |
| line count | int | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Finance team.
