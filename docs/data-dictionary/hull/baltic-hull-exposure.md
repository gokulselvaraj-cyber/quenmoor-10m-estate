# Baltic Hull Exposure

The nightly batch picks up open baltic hull exposure records and carries them into the bordereau extract.
The baltic hull exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| created by | str | 12 |
| broker ref | str | 14 |
| status code | code | 3 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
