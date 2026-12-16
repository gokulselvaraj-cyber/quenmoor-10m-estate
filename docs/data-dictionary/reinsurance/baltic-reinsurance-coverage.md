# Baltic Reinsurance Coverage

The baltic reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic reinsurance coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 10 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
