# Iberia1Project Treaty

Underwriting authority limits apply to the iberia1project treaty; amounts above the limit go to a referral queue.
Every change to a iberia1project treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 12 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |

Owner: Claims team.
