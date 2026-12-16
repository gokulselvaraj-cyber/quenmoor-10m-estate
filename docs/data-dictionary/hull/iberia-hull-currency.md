# Iberia Hull Currency

Underwriting authority limits apply to the iberia hull currency; amounts above the limit go to a referral queue.
Every change to a iberia hull currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| insured name | str | 60 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
