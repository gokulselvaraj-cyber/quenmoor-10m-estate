# Levant2Reinsurance Vessel

The nightly batch picks up open levant2reinsurance vessel records and carries them into the bordereau extract.
The levant2reinsurance vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
