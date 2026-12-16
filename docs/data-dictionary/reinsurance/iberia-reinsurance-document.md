# Iberia Reinsurance Document

The iberia reinsurance document is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open iberia reinsurance document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
