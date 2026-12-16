# Iberia1Broker Route

Every change to a iberia1broker route is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1broker route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| line count | int | 5 |
| container count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |

Owner: Finance team.
