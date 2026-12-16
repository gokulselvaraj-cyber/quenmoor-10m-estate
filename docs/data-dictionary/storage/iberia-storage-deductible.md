# Iberia Storage Deductible

Underwriting authority limits apply to the iberia storage deductible; amounts above the limit go to a referral queue.
Every change to a iberia storage deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 16 |
| sum insured | dec | 15 |
| line count | int | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Reinsurance team.
