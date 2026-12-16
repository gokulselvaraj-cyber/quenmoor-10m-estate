# Amer Fleet Accumulation

Every change to a amer fleet accumulation is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer fleet accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| currency code | code | 3 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| treaty ref | str | 12 |

Owner: Finance team.
