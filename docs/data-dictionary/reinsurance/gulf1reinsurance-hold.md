# Gulf1Reinsurance Hold

The gulf1reinsurance hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1reinsurance hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
