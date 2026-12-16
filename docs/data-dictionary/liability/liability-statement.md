# Liability Statement

The liability statement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| created ts | ts | 26 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Underwriting team.
