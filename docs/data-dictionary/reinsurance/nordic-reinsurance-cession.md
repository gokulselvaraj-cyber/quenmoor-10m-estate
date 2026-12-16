# Nordic Reinsurance Cession

Underwriting authority limits apply to the nordic reinsurance cession; amounts above the limit go to a referral queue.
Every change to a nordic reinsurance cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 10 |
| currency code | code | 3 |
| container count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
