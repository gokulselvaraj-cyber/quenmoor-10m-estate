# Emea2Offshore Policy

Underwriting authority limits apply to the emea2offshore policy; amounts above the limit go to a referral queue.
Every change to a emea2offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| quantity | int | 9 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Finance team.
