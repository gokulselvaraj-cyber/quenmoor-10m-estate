# Emea2Hull Audit

The nightly batch picks up open emea2hull audit records and carries them into the bordereau extract.
The emea2hull audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 12 |
| priority | int | 3 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| country code | code | 2 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| port of loading | str | 5 |

Owner: Claims team.
