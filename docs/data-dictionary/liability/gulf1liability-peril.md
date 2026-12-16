# Gulf1Liability Peril

The nightly batch picks up open gulf1liability peril records and carries them into the bordereau extract.
The gulf1liability peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| status code | code | 3 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| currency code | code | 3 |

Owner: Operations team.
