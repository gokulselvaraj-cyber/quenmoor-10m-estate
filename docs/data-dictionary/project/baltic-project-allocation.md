# Baltic Project Allocation

The nightly batch picks up open baltic project allocation records and carries them into the bordereau extract.
The baltic project allocation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| line count | int | 5 |
| vessel name | str | 40 |
| country code | code | 2 |

Owner: Underwriting team.
