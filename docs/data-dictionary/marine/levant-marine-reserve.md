# Levant Marine Reserve

The nightly batch picks up open levant marine reserve records and carries them into the bordereau extract.
The levant marine reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Underwriting team.
