# Iberia Inland Recovery

Underwriting authority limits apply to the iberia inland recovery; amounts above the limit go to a referral queue.
Every change to a iberia inland recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Finance team.
