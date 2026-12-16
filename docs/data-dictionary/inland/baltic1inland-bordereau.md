# Baltic1Inland Bordereau

The nightly batch picks up open baltic1inland bordereau records and carries them into the bordereau extract.
The baltic1inland bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| inland ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |
| settlement date | date | 8 |
| created by | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |

Owner: Finance team.
