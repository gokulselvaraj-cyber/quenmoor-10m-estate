# Amer1Transit Cession

Underwriting authority limits apply to the amer1transit cession; amounts above the limit go to a referral queue.
Every change to a amer1transit cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| insured name | str | 60 |
| effective date | date | 8 |
| net amount | dec | 15 |
| currency code | code | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Reinsurance team.
