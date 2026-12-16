# Iberia1Transit Renewal

Underwriting authority limits apply to the iberia1transit renewal; amounts above the limit go to a referral queue.
Every change to a iberia1transit renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
