# Levant Inland Incident

The nightly batch picks up open levant inland incident records and carries them into the bordereau extract.
The levant inland incident is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| status code | code | 3 |
| line count | int | 5 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Underwriting team.
