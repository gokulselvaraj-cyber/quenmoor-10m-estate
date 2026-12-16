# Baltic1Hull Exclusion

The baltic1hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1hull exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| container count | int | 5 |
| peril code | code | 4 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Claims team.
