# Iberia1Broker Accumulation

Underwriting authority limits apply to the iberia1broker accumulation; amounts above the limit go to a referral queue.
Every change to a iberia1broker accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| port of loading | str | 5 |
| currency code | code | 3 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Finance team.
