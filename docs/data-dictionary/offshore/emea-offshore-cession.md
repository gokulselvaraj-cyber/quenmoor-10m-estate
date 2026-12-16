# Emea Offshore Cession

The emea offshore cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea offshore cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Underwriting team.
