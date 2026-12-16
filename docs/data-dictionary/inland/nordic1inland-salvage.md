# Nordic1Inland Salvage

The nightly batch picks up open nordic1inland salvage records and carries them into the bordereau extract.
The nordic1inland salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 12 |
| port of loading | str | 5 |
| created by | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| currency code | code | 3 |
| cargo class | code | 4 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| status code | code | 3 |

Owner: Claims team.
