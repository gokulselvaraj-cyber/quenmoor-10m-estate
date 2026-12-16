# Apac Cargo Document

The apac cargo document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac cargo document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| country code | code | 2 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Reinsurance team.
