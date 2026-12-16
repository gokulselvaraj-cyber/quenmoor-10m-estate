# Baltic1Liability Lineslip

The baltic1liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1liability lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 16 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Reinsurance team.
