# Apac1Transit Statement

The apac1transit statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1transit statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
