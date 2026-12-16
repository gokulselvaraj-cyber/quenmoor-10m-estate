# Levant Broker Premium

Underwriting authority limits apply to the levant broker premium; amounts above the limit go to a referral queue.
Every change to a levant broker premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| insured name | str | 60 |
| created ts | ts | 26 |

Owner: Underwriting team.
