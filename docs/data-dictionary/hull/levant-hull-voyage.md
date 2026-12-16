# Levant Hull Voyage

The nightly batch picks up open levant hull voyage records and carries them into the bordereau extract.
The levant hull voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| hull ref | str | 16 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Finance team.
