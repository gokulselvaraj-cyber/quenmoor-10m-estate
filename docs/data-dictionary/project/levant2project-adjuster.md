# Levant2Project Adjuster

The levant2project adjuster is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2project adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| contact email | str | 80 |

Owner: Underwriting team.
