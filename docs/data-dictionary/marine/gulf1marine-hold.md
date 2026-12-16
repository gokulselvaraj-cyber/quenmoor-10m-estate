# Gulf1Marine Hold

The gulf1marine hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1marine hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |
| priority | int | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Finance team.
