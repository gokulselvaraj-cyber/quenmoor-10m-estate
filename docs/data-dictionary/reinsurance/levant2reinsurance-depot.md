# Levant2Reinsurance Depot

The nightly batch picks up open levant2reinsurance depot records and carries them into the bordereau extract.
The levant2reinsurance depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 16 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| line count | int | 5 |
| settlement date | date | 8 |

Owner: Underwriting team.
