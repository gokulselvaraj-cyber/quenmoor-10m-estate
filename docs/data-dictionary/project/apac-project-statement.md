# Apac Project Statement

The apac project statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac project statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| status code | code | 3 |
| priority | int | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Underwriting team.
