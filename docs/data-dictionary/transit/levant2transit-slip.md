# Levant2Transit Slip

The nightly batch picks up open levant2transit slip records and carries them into the bordereau extract.
The levant2transit slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| created by | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| country code | code | 2 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
