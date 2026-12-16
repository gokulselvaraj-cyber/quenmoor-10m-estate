# Baltic1Marine Route

The baltic1marine route is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1marine route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 10 |
| status code | code | 3 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| peril code | code | 4 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
