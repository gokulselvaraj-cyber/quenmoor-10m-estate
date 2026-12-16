# Apac Project Excess

Underwriting authority limits apply to the apac project excess; amounts above the limit go to a referral queue.
Every change to a apac project excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| created by | str | 12 |
| broker ref | str | 14 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
