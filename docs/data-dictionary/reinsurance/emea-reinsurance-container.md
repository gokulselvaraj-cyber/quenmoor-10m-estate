# Emea Reinsurance Container

The nightly batch picks up open emea reinsurance container records and carries them into the bordereau extract.
The emea reinsurance container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| reinsurance ref | str | 16 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| country code | code | 2 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
