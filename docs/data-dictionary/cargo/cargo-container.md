# Cargo Container

The cargo container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the cargo container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 10 |
| line count | int | 5 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |

Owner: Reinsurance team.
