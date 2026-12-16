# Iberia1Fleet Rate

Every change to a iberia1fleet rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1fleet rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 10 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| created by | str | 12 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |

Owner: Claims team.
