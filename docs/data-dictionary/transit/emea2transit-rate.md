# Emea2Transit Rate

The nightly batch picks up open emea2transit rate records and carries them into the bordereau extract.
The emea2transit rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| contact email | str | 80 |

Owner: Finance team.
