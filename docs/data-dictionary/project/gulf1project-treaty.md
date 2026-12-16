# Gulf1Project Treaty

Underwriting authority limits apply to the gulf1project treaty; amounts above the limit go to a referral queue.
Every change to a gulf1project treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 12 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| line count | int | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |

Owner: Operations team.
