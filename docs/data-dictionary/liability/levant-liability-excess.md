# Levant Liability Excess

Every change to a levant liability excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant liability excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| created ts | ts | 26 |
| created by | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
