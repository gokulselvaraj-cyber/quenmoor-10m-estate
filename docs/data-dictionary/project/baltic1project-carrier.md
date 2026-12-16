# Baltic1Project Carrier

The baltic1project carrier is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1project carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| peril code | code | 4 |
| effective date | date | 8 |

Owner: Claims team.
