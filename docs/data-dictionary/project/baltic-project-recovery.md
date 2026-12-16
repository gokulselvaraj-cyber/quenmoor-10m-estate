# Baltic Project Recovery

The baltic project recovery is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic project recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
