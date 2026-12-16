# Emea Project Insured

Underwriting authority limits apply to the emea project insured; amounts above the limit go to a referral queue.
Every change to a emea project insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 12 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Claims team.
