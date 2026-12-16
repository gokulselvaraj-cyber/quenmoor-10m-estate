# Iberia Reinsurance Coverage

The iberia reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 12 |
| remarks | str | 120 |
| priority | int | 3 |
| container count | int | 5 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
