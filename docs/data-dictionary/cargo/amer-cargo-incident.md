# Amer Cargo Incident

Underwriting authority limits apply to the amer cargo incident; amounts above the limit go to a referral queue.
Every change to a amer cargo incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| line count | int | 5 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Finance team.
