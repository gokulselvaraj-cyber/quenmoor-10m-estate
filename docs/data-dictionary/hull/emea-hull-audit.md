# Emea Hull Audit

The emea hull audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea hull audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created by | str | 12 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Finance team.
