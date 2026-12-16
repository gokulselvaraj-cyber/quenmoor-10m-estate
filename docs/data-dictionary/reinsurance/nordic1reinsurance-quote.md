# Nordic1Reinsurance Quote

The nightly batch picks up open nordic1reinsurance quote records and carries them into the bordereau extract.
The nordic1reinsurance quote is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| status code | code | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |
| cargo class | code | 4 |

Owner: Reinsurance team.
