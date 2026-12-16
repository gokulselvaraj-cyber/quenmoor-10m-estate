# Apac1Project Condition

The nightly batch picks up open apac1project condition records and carries them into the bordereau extract.
The apac1project condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| project ref | str | 16 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| priority | int | 3 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
