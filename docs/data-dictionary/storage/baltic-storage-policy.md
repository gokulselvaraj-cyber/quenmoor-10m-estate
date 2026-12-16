# Baltic Storage Policy

The nightly batch picks up open baltic storage policy records and carries them into the bordereau extract.
The baltic storage policy is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 12 |
| remarks | str | 120 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Operations team.
