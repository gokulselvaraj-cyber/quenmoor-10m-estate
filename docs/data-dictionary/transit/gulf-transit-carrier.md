# Gulf Transit Carrier

The nightly batch picks up open gulf transit carrier records and carries them into the bordereau extract.
The gulf transit carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |

Owner: Operations team.
