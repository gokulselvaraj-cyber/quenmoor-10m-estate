# Amer1Inland Claim

Underwriting authority limits apply to the amer1inland claim; amounts above the limit go to a referral queue.
Every change to a amer1inland claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 16 |
| status code | code | 3 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| priority | int | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| vessel name | str | 40 |
| currency code | code | 3 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
