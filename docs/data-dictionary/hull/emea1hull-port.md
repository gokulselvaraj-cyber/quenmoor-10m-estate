# Emea1Hull Port

The nightly batch picks up open emea1hull port records and carries them into the bordereau extract.
The emea1hull port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 16 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Claims team.
