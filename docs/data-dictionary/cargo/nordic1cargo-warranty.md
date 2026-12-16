# Nordic1Cargo Warranty

Underwriting authority limits apply to the nordic1cargo warranty; amounts above the limit go to a referral queue.
The nordic1cargo warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |
| country code | code | 2 |
| line count | int | 5 |
| lien flag | bool | 1 |
| status code | code | 3 |
| insured name | str | 60 |
| container count | int | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Underwriting team.
