# Apac Project Inspection

The apac project inspection is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac project inspection records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| project ref | str | 16 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| broker ref | str | 14 |
| expiry date | date | 8 |

Owner: Reinsurance team.
