# Emea Hull Claim

The emea hull claim is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea hull claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| priority | int | 3 |
| contact email | str | 80 |

Owner: Operations team.
