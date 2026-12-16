# Gulf1Cargo Voyage

The nightly batch picks up open gulf1cargo voyage records and carries them into the bordereau extract.
The gulf1cargo voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| cargo ref | str | 16 |
| status code | code | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Finance team.
