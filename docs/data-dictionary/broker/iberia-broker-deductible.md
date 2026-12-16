# Iberia Broker Deductible

Underwriting authority limits apply to the iberia broker deductible; amounts above the limit go to a referral queue.
Every change to a iberia broker deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 10 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| status code | code | 3 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Claims team.
