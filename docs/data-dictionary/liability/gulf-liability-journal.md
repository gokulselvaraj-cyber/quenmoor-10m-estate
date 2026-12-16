# Gulf Liability Journal

The nightly batch picks up open gulf liability journal records and carries them into the bordereau extract.
The gulf liability journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| contact email | str | 80 |
| quantity | int | 9 |

Owner: Claims team.
