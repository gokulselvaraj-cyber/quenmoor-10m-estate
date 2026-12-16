# Apac1Offshore Surveyor

The apac1offshore surveyor is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac1offshore surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| contact email | str | 80 |
| settlement date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |

Owner: Claims team.
