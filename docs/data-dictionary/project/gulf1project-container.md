# Gulf1Project Container

The gulf1project container is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1project container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| priority | int | 3 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| status code | code | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Reinsurance team.
