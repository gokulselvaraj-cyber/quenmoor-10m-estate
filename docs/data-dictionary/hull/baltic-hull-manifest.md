# Baltic Hull Manifest

The nightly batch picks up open baltic hull manifest records and carries them into the bordereau extract.
The baltic hull manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| created by | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |

Owner: Underwriting team.
