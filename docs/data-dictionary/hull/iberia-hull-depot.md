# Iberia Hull Depot

Underwriting authority limits apply to the iberia hull depot; amounts above the limit go to a referral queue.
Every change to a iberia hull depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
