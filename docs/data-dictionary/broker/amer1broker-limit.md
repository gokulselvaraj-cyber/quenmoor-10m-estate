# Amer1Broker Limit

Underwriting authority limits apply to the amer1broker limit; amounts above the limit go to a referral queue.
The amer1broker limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Underwriting team.
