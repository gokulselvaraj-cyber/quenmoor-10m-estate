# Baltic1Marine Invoice

The baltic1marine invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1marine invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| cargo class | code | 4 |
| currency code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
