# Fleet Accumulation

The nightly batch picks up open fleet accumulation records and carries them into the bordereau extract.
The nightly batch picks up open fleet accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| peril code | code | 4 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |

Owner: Finance team.
