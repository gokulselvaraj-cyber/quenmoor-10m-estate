# Amer1Fleet Recovery

Underwriting authority limits apply to the amer1fleet recovery; amounts above the limit go to a referral queue.
The amer1fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |

Owner: Finance team.
