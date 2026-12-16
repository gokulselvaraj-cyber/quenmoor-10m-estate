# Iberia1Fleet Inspection

Underwriting authority limits apply to the iberia1fleet inspection; amounts above the limit go to a referral queue.
Every change to a iberia1fleet inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| effective date | date | 8 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
