# Emea1Hull Manifest

The nightly batch picks up open emea1hull manifest records and carries them into the bordereau extract.
The emea1hull manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| hull ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| container count | int | 5 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Claims team.
