# Iberia Hull Cancellation

Underwriting authority limits apply to the iberia hull cancellation; amounts above the limit go to a referral queue.
Every change to a iberia hull cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 16 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| priority | int | 3 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |

Owner: Claims team.
