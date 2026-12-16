# Emea Marine Slip

Underwriting authority limits apply to the emea marine slip; amounts above the limit go to a referral queue.
Every change to a emea marine slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| quantity | int | 9 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Operations team.
