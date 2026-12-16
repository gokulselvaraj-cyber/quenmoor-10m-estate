# Transit Coverage

The transit coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open transit coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Claims team.
