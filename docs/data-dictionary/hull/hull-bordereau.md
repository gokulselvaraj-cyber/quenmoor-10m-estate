# Hull Bordereau

The nightly batch picks up open hull bordereau records and carries them into the bordereau extract.
The hull bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 16 |
| quantity | int | 9 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| status code | code | 3 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| currency code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Operations team.
