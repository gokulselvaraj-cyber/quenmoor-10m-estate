# Amer1Storage Recovery

Underwriting authority limits apply to the amer1storage recovery; amounts above the limit go to a referral queue.
Every change to a amer1storage recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
