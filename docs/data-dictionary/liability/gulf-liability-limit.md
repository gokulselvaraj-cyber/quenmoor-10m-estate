# Gulf Liability Limit

The nightly batch picks up open gulf liability limit records and carries them into the bordereau extract.
The gulf liability limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 12 |
| cargo class | code | 4 |
| peril code | code | 4 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| country code | code | 2 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Claims team.
