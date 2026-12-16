# Levant2Offshore Manifest

The nightly batch picks up open levant2offshore manifest records and carries them into the bordereau extract.
The levant2offshore manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| port of loading | str | 5 |
| currency code | code | 3 |
| broker ref | str | 14 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
