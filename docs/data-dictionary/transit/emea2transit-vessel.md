# Emea2Transit Vessel

The nightly batch picks up open emea2transit vessel records and carries them into the bordereau extract.
The emea2transit vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
