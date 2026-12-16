# Baltic1Hull Excess

The baltic1hull excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1hull excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| quantity | int | 9 |

Owner: Reinsurance team.
