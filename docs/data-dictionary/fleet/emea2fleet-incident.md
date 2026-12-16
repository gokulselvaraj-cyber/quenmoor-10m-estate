# Emea2Fleet Incident

The emea2fleet incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2fleet incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| country code | code | 2 |
| port of loading | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
