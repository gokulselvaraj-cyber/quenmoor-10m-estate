# Gulf Marine Condition

The gulf marine condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf marine condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 10 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| quantity | int | 9 |
| country code | code | 2 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Underwriting team.
