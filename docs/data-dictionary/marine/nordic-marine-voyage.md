# Nordic Marine Voyage

The nightly batch picks up open nordic marine voyage records and carries them into the bordereau extract.
The nordic marine voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| status code | code | 3 |
| remarks | str | 120 |
| line count | int | 5 |
| effective date | date | 8 |
| peril code | code | 4 |
| created ts | ts | 26 |

Owner: Claims team.
