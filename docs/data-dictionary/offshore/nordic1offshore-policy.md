# Nordic1Offshore Policy

The nightly batch picks up open nordic1offshore policy records and carries them into the bordereau extract.
The nordic1offshore policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 10 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| container count | int | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| vessel name | str | 40 |

Owner: Claims team.
