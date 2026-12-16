# Iberia Marine Container

Underwriting authority limits apply to the iberia marine container; amounts above the limit go to a referral queue.
Every change to a iberia marine container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| marine ref | str | 16 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| country code | code | 2 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Finance team.
