# Nordic Reinsurance Depot

The nightly batch picks up open nordic reinsurance depot records and carries them into the bordereau extract.
The nordic reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 16 |
| line count | int | 5 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| country code | code | 2 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Finance team.
