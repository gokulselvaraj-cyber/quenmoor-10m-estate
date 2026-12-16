# Emea1Hull Commission

The emea1hull commission is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1hull commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| net amount | dec | 15 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
