# Amer1Project Insured

Underwriting authority limits apply to the amer1project insured; amounts above the limit go to a referral queue.
The amer1project insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
