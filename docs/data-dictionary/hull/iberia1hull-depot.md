# Iberia1Hull Depot

Every change to a iberia1hull depot is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1hull depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 10 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| container count | int | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| treaty ref | str | 12 |

Owner: Finance team.
