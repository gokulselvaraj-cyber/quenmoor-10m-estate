# Apac Reinsurance Vessel

The apac reinsurance vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac reinsurance vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Claims team.
