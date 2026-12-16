# Nordic Liability Carrier

The nightly batch picks up open nordic liability carrier records and carries them into the bordereau extract.
The nordic liability carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| country code | code | 2 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |

Owner: Operations team.
