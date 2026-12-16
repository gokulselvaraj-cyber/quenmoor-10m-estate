# Baltic1Liability Insured

The nightly batch picks up open baltic1liability insured records and carries them into the bordereau extract.
The baltic1liability insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| created by | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Operations team.
