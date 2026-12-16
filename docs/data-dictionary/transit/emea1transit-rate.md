# Emea1Transit Rate

The emea1transit rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1transit rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 12 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |

Owner: Finance team.
