# Iberia1Marine Condition

Every change to a iberia1marine condition is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1marine condition; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| marine ref | str | 16 |
| created by | str | 12 |
| settlement date | date | 8 |
| remarks | str | 120 |
| container count | int | 5 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
