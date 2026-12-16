# Iberia Offshore Document

Underwriting authority limits apply to the iberia offshore document; amounts above the limit go to a referral queue.
Every change to a iberia offshore document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Underwriting team.
