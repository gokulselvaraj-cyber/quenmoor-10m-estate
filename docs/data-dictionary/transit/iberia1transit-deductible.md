# Iberia1Transit Deductible

Underwriting authority limits apply to the iberia1transit deductible; amounts above the limit go to a referral queue.
Every change to a iberia1transit deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| insured name | str | 60 |
| peril code | code | 4 |
| created by | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.
