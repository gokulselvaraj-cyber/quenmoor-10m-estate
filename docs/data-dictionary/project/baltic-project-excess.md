# Baltic Project Excess

The baltic project excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic project excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 16 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
