# Nordic Hull Claim

The nordic hull claim is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic hull claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| hull ref | str | 12 |
| currency code | code | 3 |
| country code | code | 2 |
| expiry date | date | 8 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Underwriting team.
